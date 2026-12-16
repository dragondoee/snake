#include "snake.hpp"
#include <iostream>
#include <vector>

Position Snake::val_direction(Direction dir){
    switch (dir)
    {
        case Direction::UP    : return {-1, 0};
        case Direction::DOWN  : return {1, 0};
        case Direction::LEFT  : return {0, -1};
        case Direction::RIGHT : return {0, 1};
        default: return {0, 0};
    }
}

Snake::Snake(Position spawn, int length, Direction dir)
    : body{spawn}, butt{spawn}, direction{dir}, score{0}
{
    Position step{val_direction(dir)};
    Position current{spawn};

    for (int i{1}; i < length; i++)
    {
        current.y -= step.y;
        current.x -= step.x;
        body.push_back(current);
    }

    butt = {current.y - step.y, current.x - step.x};
}

void Snake::set_direction(Direction next_direction)
{
    direction = next_direction;
}

Position Snake::next_position(Position current_position)
{
    Position step{val_direction(direction)};

    return {current_position.y + step.y, current_position.x + step.x};
}

void Snake::move()
{
    butt = body.back();
    for (int i{static_cast<int>(size(body))-1}; i > 0; i--)
    {
        body[i] = body[i - 1];
    }
    body[0] = next_position(body[0]);
}

void Snake::eat_food()
{
    Position step{val_direction(direction)};

    body.push_back(butt);
    butt = {butt.y - step.y, butt.x - step.x};
    score +=1;
}