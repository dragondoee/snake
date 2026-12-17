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

void Playground::draw_snake(Snake snake)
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
    std::vector<Position> free_case {};
    for (int y{0}; y<height; y++){
        for (int x{0}; x<width; x++){
            if (is_space_game(Position (y, x)))
            {
                free_case.push_back(Position (y, x));
            }
        }
    }
    Position spawn = free_case[random_int(0, size(free_case))]; // TODO : fix if size = 0
    grid[spawn.y][spawn.x] = Sprite::Food;
}

void Playground::random_wall(int quantity)
{
    std::vector<Position> spawn_zone {};
    for (int y{1}; y<height-1; y++){
        for (int x{1}; x<width-1; x++){
            spawn_zone.push_back(Position (y, x));
        }
    }
    for (int i{0}; i<quantity; i++)
    {
        Position spawn = spawn_zone[random_int(0, size(spawn_zone))]; // TODO : fix if size = 0
        grid[spawn.y][spawn.x] = Sprite::Wall;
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

bool Playground::is_space_game(Position p)
{
    if (p.y < height && p.x < width) {
        return grid[p.y][p.x] == Sprite::Default;
    }
    return false;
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