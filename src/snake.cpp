#include "snake.hpp"
#include <vector>

// Initialisation du serpent avec une position de départ et une taille initiale.
void Snake::init(Position spawn,int length, Direction direction)
{
    Snake snake{
        .body = std::vector<Position> {spawn},
        .direction = direction,
        .score = 0
    };
}

void Snake::set_direction(Direction next_direction)
{
    direction = next_direction;
}

// Déplacer le serpent d'une case
void Snake::change_position()
{

}

// Vérifier si le serpent se heurte à lui-même
void Snake::self_collide()
{

}