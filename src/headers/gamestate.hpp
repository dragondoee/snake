#pragma once

#include "playground.hpp"
#include "snake.hpp"

struct GameState
{
    Playground playground{};
    Snake snake{{1, 1}, 1, Direction::RIGHT};
    bool gameover {false};

    void create_game();
    int select_board();
    int board_size(int board);
    int select_difficulty();
    void game_level(Playground &playground, int difficulty, int size);
};