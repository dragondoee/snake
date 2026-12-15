#include <iostream>
#include <vector>

#include "position.hpp"
#include "snake.hpp"

struct Playground
{
    int height{};
    int width{};
    std::vector<std::vector<char>> grid{};

    void generate_walls()
    {
        for (int y{0}; y<height; y++){
            grid[y][0] = '#';
            grid[y][width-1] = '#';
        }
        for (int x{0}; x<width; x++){
            grid[0][x] = '#';
            grid[height-1][x] = '#';
        }
    }

    bool is_space_game(Position p)
    {
        if (p.y < height && p.x < width) {
            return grid[p.y][p.x] == '.';
        }
        return false;
    }

    void display()
    {
        for (int y{0}; y<height; y++){
            for (int x{0}; x<width; x++){
                std::cout << grid[y][x];
            }
            std::cout << std::endl;
        }
    }
};