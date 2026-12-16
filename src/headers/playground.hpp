#pragma once
#include <vector>

#include "snake.hpp"
#include "position.hpp"

enum class Sprite : int {
    Wall        = '#',
    SnakeHead   = 'O',
    Snake       = 'o',
    Food        = 'a',
    Default     = '.'
};

struct Playground
{
    int height{};
    int width{};
    std::vector<std::vector<Sprite>> grid{};

    void generate_walls();
    void generate_snake(Snake snake);
    void generate_food();
    void snake_collider(Snake snake);
    bool is_space_game(Position p);
    void display();
};