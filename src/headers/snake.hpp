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
    Position butt {};
    Direction direction {};
    int score {0};

    Snake(Position spawn,int length, Direction direction);
    Position val_direction(Direction dir);
    void set_direction(Direction next_direction);
    Position next_position(Position current_position);
    void move();
    void eat_food();
};