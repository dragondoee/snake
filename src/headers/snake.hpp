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

    Snake(const Position spawn,const int length, const Direction direction);
    Position val_direction(const Direction dir);
    void set_direction(const Direction next_direction);
    Position next_position(const Position current_position);
    void move();
    void eat_food();
};