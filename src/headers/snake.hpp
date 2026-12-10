#pragma once

#include <vector>
#include "position.hpp"

enum class Direction {
    up,
    down,
    left,
    right,
};

struct Snake
{
    std::vector<Position> body {};
    Direction direction {};
    int score {0};
};