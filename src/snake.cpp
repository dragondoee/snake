#include "snake.hpp"
#include <vector>

Position val_direction(Direction direction){
    switch (direction)
    {
        case Direction::UP    : return {-1, 0};
        case Direction::DOWN  : return {1, 0};
        case Direction::LEFT  : return {0, -1};
        case Direction::RIGHT : return {0, 1};
        default: return {0, 0};
    }
}

Snake::Snake(Position spawn, int length, Direction dir)
    : body{spawn}, direction{dir}, score{0}
{
    Position step{val_direction(dir)};
    Position current{spawn};

    for (int i{1}; i < length; i++)
    {
        current.x -= step.x;
        current.y -= step.y;
        body.push_back(current);
    }
}

void Snake::set_direction(Direction next_direction)
{
    direction = next_direction;
}

Position Snake::next_position()
{
    Position head{body[0]};
    Position step{val_direction(direction)};

    return {head.y + step.y, head.x + step.x};
}

// Déplacer le serpent d'une case
void Snake::change_position()
{

}

// Vérifier si le serpent se heurte à lui-même
void Snake::self_collide()
{

}