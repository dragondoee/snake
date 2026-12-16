#include <iostream>

#include "gamestate.hpp"
#include "playground.hpp"
#include "snake.hpp"

int GameState::select_board()
{
    int board{};

    std::cout << "Bienvenue dans le jeu du Snake\n";
    std::cout << "Choisissez la taille du plateau :\n";
    std::cout << "1. Petit (15x15)\n";
    std::cout << "2. Moyen (20x20)\n";
    std::cout << "3. Grand (30x20)\n" << std::endl;
    do {
        if (std::cin.fail()) {
            std::cout << "Veuillez entrer le numéro du plateau" << std::endl;
            std::cin.clear();
            std::cin.ignore(255, '\n');
        }
        std::cout << "Plateau n°";
        std::cin >> board;
    } while (board <=0 || board >3);
    std::cout << std::endl;
    return board;
}

int GameState::board_size(int board)
{
    switch (board)
    {
        case 1 : return 15;
        case 2 : return 20;
        case 3 : return 30;
        default: return 10;
    }
}

void GameState::create_game()
{
    int size {board_size(select_board())};
    playground = Playground {
        size, 
        size, 
        std::vector<std::vector<Sprite>> (size, std::vector(size, Sprite::Default))
    };
    playground.draw_walls();
    playground.draw_food();

    int middle{static_cast<int>(size/2)};
    int lenght{3};
    snake = Snake {{middle, middle-lenght}, lenght, Direction::RIGHT};
}
