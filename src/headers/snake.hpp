#pragma once

#include <vector>
#include "position.hpp"

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
};

struct Snake
{
    std::vector<Position> body {};
    Direction direction {};
    int score {0};

    Snake(Position spawn,int length, Direction direction);
    void set_direction(Direction next_direction);
    Position next_position(Position current_position);
    void change_position();
    void eat_food();
};