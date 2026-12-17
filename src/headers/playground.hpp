#pragma once

#include <vector>
#include <terminal_ctrl.hpp>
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
    void draw_snake(const Snake snake);
    void draw_food();
    void random_wall(const int quantity);
    void custom_lvl();
    bool snake_collider(Snake &snake);
    bool is_space_game(const Position p);
    std::vector<Position> get_default_case();
    void display();
};

terminal_ctrl::ColorCode sprite_color(Sprite const sprite);