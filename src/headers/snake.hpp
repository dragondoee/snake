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
    void changeDirection(Direction direction);
    void changePosition();
    void selfCollide();
};