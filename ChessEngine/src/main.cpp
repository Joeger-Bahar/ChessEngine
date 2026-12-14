#include "core/engine.hpp"
#include "bot/bot.hpp"
#include "uci/uci.hpp"
#include "bot/opening.hpp"

#include "test.hpp"

#include <memory>

// TODO: Pawn hash (for eval of pawn positions)
// TODO: Asymmetric search
// 
// Eval order:
// Bishop
// Queens (pst)
// General
// Rooks
// Knight
// Pawn
// King Safety
// row col 0, 0 is a8

int main()
{
    GameState::uci = true; // Used for bot v. bot iteration testing
    std::unique_ptr<Engine> chessEngine = std::make_unique<Engine>();

	std::unique_ptr<Bot> whiteBot = std::make_unique<Bot>(chessEngine.get(), Color::WHITE);
    std::unique_ptr<Bot> blackBot = std::make_unique<Bot>(chessEngine.get(), Color::BLACK);

    if (GameState::uci)
    {
        Uci uci(chessEngine.get(), whiteBot.get());
        uci.Loop();
    }
    else
    {
        //chessEngine->SetBot(whiteBot.get());
        chessEngine->SetBot(blackBot.get());

        while (1)
        {
            //PerftDebug(chessEngine.get(), 3);
            chessEngine->Update();
        }
    }

	return 0;
}