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

    void draw_walls();
    void draw_snake(Snake snake);
    void draw_food();
    void random_wall(int quantity);
    void custom_lvl();
    bool snake_collider(Snake &snake);
    bool is_space_game(Position p);
    std::vector<Position> get_default_case();
    void display();
};