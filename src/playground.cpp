#include <iostream>
#include <vector>

#include "gamestate.hpp"
#include "playground.hpp"
#include "random.hpp"

void Playground::draw_walls()
{
    for (int y{0}; y<height; y++){
        grid[y][0] = Sprite::Wall;
        grid[y][width-1] = Sprite::Wall;
    }
    for (int x{0}; x<width; x++){
        grid[0][x] = Sprite::Wall;
        grid[height-1][x] = Sprite::Wall;
    }
}

void Playground::draw_snake(const Snake snake)
{
    grid[snake.butt.y][snake.butt.x] = Sprite::Default;
    for(Position part : snake.body)
    {
        grid[part.y][part.x] = Sprite::Snake;
    }
    grid[snake.body[0].y][snake.body[0].x] = Sprite::SnakeHead;
}

void Playground::draw_food()
{
    std::vector<Position> free_case {get_default_case()};
    if (size(free_case)>0)
    {
        Position spawn = free_case[random_int(0, size(free_case)-1)];
        grid[spawn.y][spawn.x] = Sprite::Food;
    }
}

void Playground::random_wall(const int quantity)
{
    std::vector<Position> spawn_zone {get_default_case()};
    for (int i{0}; i<quantity; i++)
    {
        if (size(spawn_zone)>0)
        {
            Position spawn = spawn_zone[random_int(0, size(spawn_zone))];
            grid[spawn.y][spawn.x] = Sprite::Wall;
        }
    }
}

void Playground::custom_lvl()
{
    //  TODO
}

bool Playground::snake_collider(Snake &snake)
{
    Position next_position{snake.next_position(snake.body[0])};
    switch (grid[next_position.y][next_position.x])
    {
        case Sprite::Wall:
            return true;
        case Sprite::Snake:
            return true;
        case Sprite::Food:
            snake.eat_food();
            draw_food();
            return false;
        default:
            return false;
    }
}

bool Playground::is_space_game(const Position p)
{
    if (p.y < height && p.x < width) {
        return grid[p.y][p.x] == Sprite::Default;
    }
    return false;
}

std::vector<Position> Playground::get_default_case()
{
    std::vector<Position> default_case {};
    for (int y{0}; y<height; y++){
        for (int x{0}; x<width; x++){
            if (is_space_game({y, x}))
            {
                default_case.push_back({y, x});
            }
        }
    }
    return default_case;
}

void Playground::display()
{
    for (int y{0}; y<height; y++){
        for (int x{0}; x<width; x++){
            std::cout << static_cast<char>(grid[y][x]);
        }
        std::cout << std::endl;
    }
}