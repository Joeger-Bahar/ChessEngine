"""
Texel tuner for the evaluation weights in evalParams.hpp.

It changes every weight so that your eval predicts Stockfish's evaluation of about 600,000 positions from
Stockfish games as closely as possible. Both evals are turned into a win chance with a sigmoid, and the
average squared difference between the two (the "error") is made as small as possible with Adam, a gradient
method: every iteration it works out which way each weight should move to lower the error, and moves all of
them a step that way.

The positions are stored as features: for every position, how many times each weight counts for White minus
Black, plus the inputs of king danger and complexity, which aren't simple sums. They were made with your eval's
code (with the Space fix), so they fit it as long as the eval code doesn't change. The numbers in
evalParams.hpp can be anything: the tuner starts from them.

Run:    python tune.py
Needs:  Python with numpy and scipy (pip install numpy scipy), and about 2 GB of free memory.
        For the live graph of the error also matplotlib (pip install matplotlib).
"""
import re
import sys
import time
from pathlib import Path

import numpy as np
import scipy.sparse as sp

# ============================================================
# CONFIGURATION
# ============================================================

HERE = Path(__file__).resolve().parent
PARAMS_IN = Path(r"C:\Users\Joeger\source\repos\ChessEngine\ChessEngine\src\core\evalParams.hpp")  # Start from these
PARAMS_OUT = HERE / "evalParams_tuned.hpp"     # The same file with the tuned numbers
TRAIN = HERE / "data" / "train.npz"            # Positions it learns from
TEST = HERE / "data" / "test.npz"              # Positions from other games, only to check the result

ITERATIONS = 1000
STEP = 4.0             # How far (in centipawns) a weight can move per iteration at the start; it shrinks to 5%
L2 = 1e-9              # Pulls rarely used weights slightly toward 0 (not the piece values)
K = 106.0              # Sigmoid scale in centipawns: win chance = 1 / (1 + exp(-eval / K))
PRINT_EVERY = 50

GRAPH = True                               # Show the error in a window while it runs (needs matplotlib)
GRAPH_FILE = HERE / "tuning_error.png"     # The finished graph is also saved here
GRAPH_EVERY = 10                           # Iterations between graph updates
ZOOM_FROM = 50                             # The right half shows the run from here on, zoomed in

# ============================================================
# The weights, in the order the features use them. [] is a single S, [n] an array, [a, b] a 2D array.
LINEAR = [
    ("PieceValue", [5]), ("PST", [6, 64]),
    ("MobilityKnight", [9]), ("MobilityBishop", [14]), ("MobilityRook", [15]), ("MobilityQueen", [28]),
    ("BishopPair", []), ("KnightPawns", []), ("RookPawns", []),
    ("Isolated", []), ("Doubled", []), ("Backward", []), ("WeakUnopposed", []), ("BlockedPawn", [8]),
    ("Phalanx", [8]), ("Supported", [8]),
    ("PassedRank", [8]), ("PassedOurKing", [8]), ("PassedTheirKing", [8]),
    ("PassedFreePath", [8]), ("PassedSafeStop", [8]), ("PassedBlocked", [8]),
    ("KnightOutpost", []), ("BishopOutpost", []), ("ReachableOutpost", []), ("MinorBehindPawn", []),
    ("BishopPawns", []), ("BishopLongDiagonal", []), ("KnightKingDistance", []), ("BishopKingDistance", []),
    ("RookOpenFile", []), ("RookSemiOpenFile", []), ("RookOnQueenFile", []), ("TrappedRook", []),
    ("ThreatByMinor", [6]), ("ThreatByRook", [6]), ("ThreatByKing", []), ("Hanging", []),
    ("WeakQueenProtection", []), ("RestrictedPiece", []), ("ThreatBySafePawn", []), ("ThreatByPawnPush", []),
    ("KnightOnQueen", []), ("SliderOnQueen", []),
    ("Shelter", [4, 8]), ("Storm", [4, 8]), ("BlockedStorm", [8]), ("KingOnFile", [2, 2]),
    ("PawnlessFlank", []), ("FlankAttacks", []), ("KingPawnDistance", []), ("Space", []), ("Tempo", []),
]
SIZES = [(name, int(np.prod(shape)) if shape else 1) for name, shape in LINEAR]
NL = sum(n for _, n in SIZES)      # Linear weights (each has a middlegame and an endgame value)
ND, NC = 14, 8                     # King danger weights (S), complexity weights (int)

# One record per position
REC = np.dtype([("nnz", "<i4"), ("phase", "<i4"), ("scale", "<i4"), ("sf", "<i4"), ("result", "<f4"),
                ("eval", "<i4"), ("dangerOn", "<i4", (2,)), ("danger", "<i4", (2, ND)), ("stmWhite", "<i4"),
                ("complexity", "<i4", (NC,))])


# ----- Reading and writing evalParams.hpp -----

def body_span(text, name):
    """Start and end of the initializer of `constexpr S/int name... = ...;`"""
    m = re.search(r"constexpr\s+(?:S|int)\s+" + name + r"\b[^=;]*=", text)
    if not m:
        sys.exit(f"{name} not found in {PARAMS_IN}")
    i = j = m.end()
    depth = 0
    while j < len(text):
        if text.startswith("//", j):
            j = text.index("\n", j)
            continue
        c = text[j]
        if c in "{(":
            depth += 1
        elif c in "})":
            depth -= 1
        elif c == ";" and depth == 0:
            break
        j += 1
    return i, j


def numbers(text):
    """The integers in a piece of code, skipping comments: list of (start, end, value)"""
    return [(m.start(), m.end(), int(m.group(0))) for m in re.finditer(r"//[^\n]*|-?\d+", text)
            if not m.group(0).startswith("//")]


def constants():
    """(name in the file, how many numbers) in reading order"""
    out = []
    for name, n in SIZES:
        if name == "PST":
            out += [("RawPSTMid", 384), ("RawPSTEnd", 384)]
        else:
            out.append((name, 2 * n))
    return out + [("Danger", 2 * ND), ("Complexity", NC)]


def read_weights(path):
    text = path.read_text(encoding="latin-1")
    vals = {}
    for name, count in constants():
        a, b = body_span(text, name)
        v = [x for _, _, x in numbers(text[a:b])]
        if len(v) != count:
            sys.exit(f"{name}: expected {count} numbers, found {len(v)}")
        vals[name] = v
    theta = np.zeros(2 * NL + 2 * ND + NC)
    k = 0
    for name, n in SIZES:
        if name == "PST":
            theta[k:k + n] = vals["RawPSTMid"]
            theta[NL + k:NL + k + n] = vals["RawPSTEnd"]
        else:
            theta[k:k + n] = vals[name][0::2]
            theta[NL + k:NL + k + n] = vals[name][1::2]
        k += n
    theta[2 * NL:2 * NL + ND] = vals["Danger"][0::2]
    theta[2 * NL + ND:2 * NL + 2 * ND] = vals["Danger"][1::2]
    theta[2 * NL + 2 * ND:] = vals["Complexity"]
    return theta


def write_weights(path_in, path_out, theta):
    t = np.rint(theta).astype(int)
    new = {}
    k = 0
    for name, n in SIZES:
        mg, eg = t[k:k + n], t[NL + k:NL + k + n]
        if name == "PST":
            new["RawPSTMid"], new["RawPSTEnd"] = list(mg), list(eg)
        else:
            new[name] = [x for pair in zip(mg, eg) for x in pair]
        k += n
    dm, de = t[2 * NL:2 * NL + ND], t[2 * NL + ND:2 * NL + 2 * ND]
    new["Danger"] = [x for pair in zip(dm, de) for x in pair]
    new["Complexity"] = list(t[2 * NL + 2 * ND:])
    text = path_in.read_text(encoding="latin-1")
    for name, _ in constants():
        a, b = body_span(text, name)
        body = text[a:b]
        out, last = [], 0
        for (s, e, _), v in zip(numbers(body), new[name]):
            out += [body[last:s], str(int(v))]
            last = e
        out.append(body[last:])
        text = text[:a] + "".join(out) + text[b:]
    path_out.write_text(text, encoding="latin-1")


# ----- The eval as the tuner sees it -----

def load(path):
    d = np.load(path)
    pos, spr = d["pos"], d["sp"].reshape(-1, 2)
    rows = np.repeat(np.arange(len(pos), dtype=np.int64), pos["nnz"])
    X = sp.csr_matrix((spr[:, 1].astype(np.float32), (rows, spr[:, 0].astype(np.int64))), shape=(len(pos), NL))
    return pos, X


S_MG, S_EG = slice(0, NL), slice(NL, 2 * NL)
S_DM, S_DE, S_CW = slice(2 * NL, 2 * NL + ND), slice(2 * NL + ND, 2 * NL + 2 * ND), slice(2 * NL + 2 * ND, None)
SIDE = np.array([1.0, -1.0])        # White's danger counts for White, Black's against


def sigmoid(x):
    return 1.0 / (1.0 + np.exp(-x))


class Data:
    def __init__(self, pos, X):
        self.X, self.XT = X, X.T.tocsr()
        self.D = pos["danger"].astype(np.float64)          # (n, 2, ND): danger inputs for each side's attack
        self.on = pos["dangerOn"].astype(np.float64)       # (n, 2): enough attackers for danger to count
        self.CF = pos["complexity"].astype(np.float64)     # (n, NC)
        self.phase = pos["phase"] / 24.0
        self.scale = pos["scale"] / 64.0
        self.y = sigmoid(pos["sf"] / K)                     # Stockfish's win chance: the target


def forward(t, d):
    """The eval in floating point, White's view, and what the gradient needs."""
    mg, eg = d.X @ t[S_MG], d.X @ t[S_EG]
    am = np.einsum("nsk,k->ns", d.D, t[S_DM])
    ae = np.einsum("nsk,k->ns", d.D, t[S_DE])
    pm, pe = np.maximum(am, 0), np.maximum(ae, 0)
    mg = mg + (d.on * pm * pm / 720.0) @ SIDE       # King danger: squared in the middlegame
    eg = eg + (d.on * pe / 20.0) @ SIDE
    c = d.CF @ t[S_CW]                               # Complexity moves the endgame score toward or away from 0
    sign = np.sign(eg)
    active = c > -np.abs(eg)
    eg = np.where(active, eg + sign * c, 0.0)
    E = mg * d.phase + eg * (1 - d.phase) * d.scale
    return E, (pm, ae, sign, active)


def loss_and_grad(t, d, reg):
    E, (pm, ae, sign, active) = forward(t, d)
    p = sigmoid(E / K)
    r = p - d.y
    g = 2 * r * p * (1 - p) / K / len(E)            # d(error) / d(eval) per position
    gm, ge = g * d.phase, g * (1 - d.phase) * d.scale * active
    grad = np.zeros_like(t)
    grad[S_MG] = d.XT @ gm
    grad[S_EG] = d.XT @ ge
    grad[S_DM] = np.einsum("ns,nsk->k", gm[:, None] * d.on * SIDE * 2 * pm / 720.0, d.D)
    grad[S_DE] = np.einsum("ns,nsk->k", ge[:, None] * d.on * SIDE * (ae > 0) / 20.0, d.D)
    grad[S_CW] = (ge * sign) @ d.CF
    return np.mean(r * r), grad + reg * t


def error(t, d):
    return float(np.mean((sigmoid(forward(t, d)[0] / K) - d.y) ** 2))


def engine_error(t, pos, X):
    """The error of exactly what the C++ eval computes (whole numbers, integer division)."""
    t = np.rint(t).astype(np.int64)
    def trunc_div(a, b):
        q = np.abs(a) // b
        return np.where(a < 0, -q, q)
    mg = (X @ t[S_MG].astype(np.float64)).round().astype(np.int64)
    eg = (X @ t[S_EG].astype(np.float64)).round().astype(np.int64)
    D, on = pos["danger"].astype(np.int64), pos["dangerOn"].astype(bool)
    dm, de = D @ t[S_DM], D @ t[S_DE]
    mg += (np.where(on, np.maximum(dm, 0) ** 2 // 720, 0) * [1, -1]).sum(1)
    eg += (np.where(on, np.maximum(de, 0) // 20, 0) * [1, -1]).sum(1)
    c = pos["complexity"].astype(np.int64) @ t[S_CW]
    eg = eg + np.sign(eg) * np.maximum(c, -np.abs(eg))
    ph, sc = pos["phase"].astype(np.int64), pos["scale"].astype(np.int64)
    E = trunc_div(mg * ph + trunc_div(eg * (24 - ph) * sc, 64), 24)
    return float(np.mean((sigmoid(E / K) - sigmoid(pos["sf"] / K)) ** 2))


class LiveGraph:
    """The error per iteration: the whole run on the left, zoomed in after the first fast drop on the right."""
    INK, SECONDARY, GRID, AXIS = "#191919", "#666666", "#e7e7e7", "#c2c2c2"
    LEARN, WATCH = "#257de0", "#f47230"

    def __init__(self, iterations):
        import matplotlib
        import matplotlib.pyplot as plt
        from matplotlib.ticker import FormatStrFormatter
        self.plt, self.iterations = plt, iterations
        plt.rcParams["font.family"] = "sans-serif"
        plt.rcParams["font.sans-serif"] = ["Segoe UI", "DejaVu Sans"]
        try:
            plt.ion()
            self.fig, axes = plt.subplots(1, 2, figsize=(11, 4.8))
            self.live = matplotlib.get_backend().lower() != "agg"
        except Exception:                                   # No screen: just save the picture at the end
            plt.switch_backend("Agg")
            self.fig, axes = plt.subplots(1, 2, figsize=(11, 4.8))
            self.live = False
        self.fig.patch.set_facecolor("white")
        self.title = self.fig.suptitle("Tuning the eval weights", x=0.06, y=0.97, ha="left", fontsize=14, color=self.INK)
        self.subtitle = self.fig.text(0.06, 0.885, "", ha="left", fontsize=10, color=self.SECONDARY)
        self.xs, self.learn, self.wx, self.watch = [], [], [], []
        self.lines = []
        for ax, name in zip(axes, ("All iterations", f"From iteration {ZOOM_FROM}, zoomed in")):
            ax.set_facecolor("white")
            for side in ("top", "right"):
                ax.spines[side].set_visible(False)
            for side in ("left", "bottom"):
                ax.spines[side].set_color(self.AXIS)
                ax.spines[side].set_linewidth(0.8)
            ax.grid(axis="y", color=self.GRID, linewidth=0.8)
            ax.set_axisbelow(True)
            ax.tick_params(colors=self.SECONDARY, labelsize=9, length=0)
            ax.yaxis.set_major_formatter(FormatStrFormatter("%.4f"))
            ax.set_title(name, loc="left", fontsize=10, color=self.SECONDARY)
            ax.set_xlabel("iteration", fontsize=9, color=self.SECONDARY)
            l1, = ax.plot([], [], color=self.LEARN, linewidth=1.6, solid_capstyle="round", solid_joinstyle="round",
                          label="Positions it learns from")
            l2, = ax.plot([], [], color=self.WATCH, linewidth=1.6, solid_capstyle="round", solid_joinstyle="round",
                          label="Positions it only watches")
            self.lines.append((ax, l1, l2))
        axes[0].set_ylabel("error (lower is better)", fontsize=9, color=self.SECONDARY)
        axes[0].set_xlim(0, iterations)
        axes[1].set_xlim(ZOOM_FROM, iterations)
        self.fig.legend(handles=[self.lines[0][1], self.lines[0][2]], loc="upper right", bbox_to_anchor=(0.98, 0.985),
                        ncol=2, frameon=False, fontsize=9, labelcolor=self.SECONDARY)
        self.labels = [axes[1].text(0, 0, "", fontsize=9, color=self.INK, va="center"),
                       axes[1].text(0, 0, "", fontsize=9, color=self.INK, va="center")]
        self.fig.subplots_adjust(left=0.08, right=0.86, top=0.8, bottom=0.12, wspace=0.28)
        if self.live:
            self.plt.show(block=False)

    def add(self, it, learn=None, watch=None):
        if learn is not None:
            self.xs.append(it); self.learn.append(learn)
        if watch is not None:
            self.wx.append(it); self.watch.append(watch)

    def update(self, it):
        self.subtitle.set_text(f"Iteration {it} of {self.iterations}")
        for i, (ax, l1, l2) in enumerate(self.lines):
            l1.set_data(self.xs, self.learn)
            l2.set_data(self.wx, self.watch)
            lo = 0 if i == 0 else ZOOM_FROM
            ys = [y for x, y in zip(self.xs, self.learn) if x >= lo] + [y for x, y in zip(self.wx, self.watch) if x >= lo]
            if ys:
                pad = (max(ys) - min(ys)) * 0.08 or 1e-5
                ax.set_ylim(min(ys) - pad, max(ys) + pad)
        # Direct labels at the ends of the zoomed-in lines
        ax = self.lines[1][0]
        if self.xs and self.xs[-1] >= ZOOM_FROM:
            self.labels[0].set_position((self.xs[-1] + self.iterations * 0.01, self.learn[-1]))
            self.labels[0].set_text(f"learning {self.learn[-1]:.5f}")
        if self.wx and self.wx[-1] >= ZOOM_FROM:
            self.labels[1].set_position((self.wx[-1] + self.iterations * 0.01, self.watch[-1]))
            self.labels[1].set_text(f"watched {self.watch[-1]:.5f}")
        self.refresh(draw=True)

    def refresh(self, draw=False):
        """Keeps the window responsive (call every iteration); draws when asked"""
        if not self.live:
            return
        try:
            if draw:
                self.fig.canvas.draw_idle()
                self.plt.pause(0.001)
            else:
                self.fig.canvas.flush_events()
        except Exception:
            self.live = False                               # The window was closed: keep tuning without it

    def finish(self, start_check, tuned_check, path):
        self.update(self.iterations)
        self.subtitle.set_text(f"Done, {self.iterations} iterations. Error on positions from games it never saw: "
                               f"{start_check:.4f} before, {tuned_check:.4f} after")
        self.fig.savefig(path, dpi=150, facecolor="white")
        print(f"Saved the graph as {path}")
        if self.live:
            print("Close the graph window to finish.")
            self.plt.ioff()
            self.plt.show()


def make_graph():
    if not GRAPH:
        return None
    try:
        return LiveGraph(ITERATIONS)
    except ImportError:
        print("No graph: matplotlib isn't installed (pip install matplotlib)")
        return None


def main():
    theta = read_weights(PARAMS_IN)
    start = theta.copy()
    print(f"Starting weights: {PARAMS_IN}")

    t0 = time.time()
    pos, X = load(TRAIN)
    test_pos, test_X = load(TEST)
    n = len(pos)
    check = np.zeros(n, bool)
    check[np.random.default_rng(0).permutation(n)[:n // 20]] = True      # 5% to watch while it learns
    train, watch = Data(pos[~check], X[~check]), Data(pos[check], X[check])
    print(f"{n:,} positions ({(~check).sum():,} to learn from, {check.sum():,} to watch), "
          f"{2 * NL + 2 * ND + NC} weights, loaded in {time.time() - t0:.0f} s")

    reg = np.zeros_like(theta)
    reg[:2 * NL] = L2
    reg[0:5] = reg[NL:NL + 5] = 0                    # No pull on the piece values
    step_scale = np.ones_like(theta)
    step_scale[S_DM] = step_scale[S_DE] = 0.5        # The danger weights are squared, so smaller steps
    step_scale[S_CW] = 0.25

    graph = make_graph()
    e0, w0 = error(theta, train), error(theta, watch)
    print(f"\n{'iteration':>9}  {'error':>9}  {'watched':>9}")
    print(f"{0:9d}  {e0:9.6f}  {w0:9.6f}")
    if graph:
        graph.add(0, e0, w0)
        graph.update(0)
    m1, m2 = np.zeros_like(theta), np.zeros_like(theta)
    b1, b2 = 0.9, 0.999
    t0 = time.time()
    for it in range(1, ITERATIONS + 1):
        L, g = loss_and_grad(theta, train, reg)
        m1 = b1 * m1 + (1 - b1) * g                  # Adam: running average of the gradient...
        m2 = b2 * m2 + (1 - b2) * g * g              # ...and of its square, so every weight gets a step that fits it
        lr = STEP * (0.05 + 0.95 * 0.5 * (1 + np.cos(np.pi * it / ITERATIONS)))
        theta -= lr * step_scale * (m1 / (1 - b1 ** it)) / (np.sqrt(m2 / (1 - b2 ** it)) + 1e-12)
        report = it % PRINT_EVERY == 0 or it == ITERATIONS
        if graph:
            graph.add(it - 1, learn=L)                   # L is the error before this iteration's step
        if report or (graph and (it % GRAPH_EVERY == 0 or it <= 30)):   # Every iteration at first: it drops fast
            w = error(theta, watch)
            if report:
                print(f"{it:9d}  {L:9.6f}  {w:9.6f}   {time.time() - t0:.0f} s", flush=True)
            if graph:
                graph.add(it, watch=w)
                graph.update(it)
        elif graph:
            graph.refresh()

    start_check, tuned_check = engine_error(start, test_pos, test_X), engine_error(theta, test_pos, test_X)
    print(f"\nError on positions from other games (the real check), with whole-number weights like the engine:")
    print(f"  starting weights {start_check:.6f}")
    print(f"  tuned weights    {tuned_check:.6f}")
    print("\nPiece values (middlegame, endgame):")
    for i, name in enumerate(["pawn", "knight", "bishop", "rook", "queen"]):
        print(f"  {name:7s} ({start[i]:5.0f}, {start[NL + i]:5.0f})  ->  ({theta[i]:5.0f}, {theta[NL + i]:5.0f})")

    write_weights(PARAMS_IN, PARAMS_OUT, theta)
    print(f"\nWrote {PARAMS_OUT}. Copy it over core\\evalParams.hpp to use it.")
    if graph:
        graph.finish(start_check, tuned_check, GRAPH_FILE)


if __name__ == "__main__":
    main()
