#pragma once
#include <vector>

#include "position.hpp"

struct Playground
{
    int height{};
    int width{};
    std::vector<std::vector<char>> grid{};

    void generate_walls();
    bool is_space_game(Position p);
    void spawn_food();
    void display();
};