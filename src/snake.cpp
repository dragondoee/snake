#include "snake.hpp"
#include <vector>

// Initialisation du serpent avec une position de départ et une taille initiale.
void Snake::init(Position spawn,int length, Direction direction)
{
    Snake const snake{
        .body = std::vector<Position> {spawn},
        .direction = direction,
    };
}

// Changer la direction du serpent
void Snake::changeDirection(Direction direction)
{
    direction = direction;
}

// Déplacer le serpent d'une case
void Snake::changePosition()
{

}

// Vérifier si le serpent se heurte à lui-même
void Snake::selfCollide()
{

}