#include <iostream>
#include <vector>

#include <terminal_ctrl.hpp>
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
            Position spawn{};
            do {
                spawn = spawn_zone[random_int(0, size(spawn_zone))];
            } while (spawn.y == static_cast<int>(height/2));
            grid[spawn.y][spawn.x] = Sprite::Wall;
        }
    }
}

std::vector<std::string> get_motif(int width)
{
    switch (width)
    {
        case 15:
            return {
                {"##..###..##"},
                {"#.........#"},
                {".....#....."},
                {"#...###...#"},
            };
        case 20:
            return {
                {"###...####...###"},
                {"#......##......#"},
                {"#..............#"},
                {""},
                {"#......##......#"},
                {"#.....####.....#"},
            };
        case 30:
            return {
                {".####.....######.....####."},
                {".#..........##..........#."},
                {".#......................#."},
                {".#......................#."},
                {""},
                {""},
                {".#......................#."},
                {".#..........##..........#."},
                {".#.........####.........#."},
                {".####.....######.....####."},
            };
        default:
            return {{""}};
    }
}

void Playground::custom_lvl()
{
    std::vector<std::string> motif {get_motif(width)};

    for (int y{0}; y < static_cast<int>(size(motif)); y++)
    {
        for (int x{0}; x < static_cast<int>(size(motif[y])); x++)
        {
            if (static_cast<char>(motif[y][x]) == static_cast<char>(Sprite::Wall))
            {
                grid[y+2][x+2] = Sprite::Wall;
                grid[height-3-y][x+2] = Sprite::Wall;
            }
        }
    }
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

terminal_ctrl::ColorCode sprite_color(Sprite const sprite) {
    switch (sprite)
    {
        case Sprite::Wall       : return terminal_ctrl::ColorCode::WHITE;
        case Sprite::SnakeHead  : return terminal_ctrl::ColorCode::GREEN;
        case Sprite::Snake      : return terminal_ctrl::ColorCode::GREEN;
        case Sprite::Food       : return terminal_ctrl::ColorCode::RED;
        case Sprite::Default    : return terminal_ctrl::ColorCode::DARKGREY;

        default: return terminal_ctrl::ColorCode::DARKGREY;
    }
}

void Playground::display()
{
    for (int y{0}; y<height; y++){
        for (int x{0}; x<width; x++){
            std::string_view color = ansi_code_from_color_code(sprite_color(grid[y][x]));
            std::cout << color << static_cast<char>(grid[y][x]) << color;
        }
        std::cout << std::endl;
    }
}