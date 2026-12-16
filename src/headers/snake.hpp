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

    void init(Position spawn,int length, Direction direction);
    void set_direction(Direction next_direction);
    void change_position();
    void self_collide();
};