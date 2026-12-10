#include "snake.hpp"
#include <vector>

// Initialisation du serpent avec une position de départ et une taille initiale.
void init(Position spawn,int length, Direction direction)
{
    Snake const snake{
        .body = std::vector<Position> {spawn},
        .direction = direction,
    };
}

// Changer la direction du serpent
void changeDirection(Snake snake, Direction direction)
{
    snake.direction = direction;
}

// Déplacer le serpent d'une case
void changePosition(Snake snake)
{

}

// Vérifier si le serpent se heurte à lui-même
void selfColide(Snake snake)
{

}

int main()
{
    return 0;
}