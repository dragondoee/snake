#include <iostream>
#include <vector>

#include "playground.hpp"
#include "position.hpp"
#include "snake.hpp"
#include "random.hpp"

void Playground::generate_walls()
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

void Playground::generate_snake(Snake snake)
{
    for(Position part : snake.body)
    {
        grid[part.y][part.x] = Sprite::Snake;
    }
    grid[snake.body[0].y][snake.body[0].x] = Sprite::SnakeHead;
}

void Playground::generate_food()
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
    Position spawn = free_case[random_int(0, size(free_case))];
    grid[spawn.y][spawn.x] = Sprite::Food;
}

void Playground::snake_collider(Snake snake)
{
    Position next_position{snake.next_position(snake.body[0])};
    switch (grid[next_position.y][next_position.x])
    {
        case Sprite::Wall:
            /* code */
            break;
        case Sprite::Snake:
            /* code */
            break;
        case Sprite::Food:
            snake.score +=1;
            generate_food();
            break;
        default:
            break;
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