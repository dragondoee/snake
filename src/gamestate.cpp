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

int GameState::board_size(const int board)
{
    switch (board)
    {
        case 1 : return 15;
        case 2 : return 20;
        case 3 : return 30;
        default: return 10;
    }
}

int GameState::select_difficulty()
{
    int difficulty{};

    std::cout << "Choisissez le niveau de difficulté :\n";
    std::cout << "1. Aucune\n";
    std::cout << "2. Facile \n";
    std::cout << "3. Moyen \n";
    std::cout << "4. Difficile \n" << std::endl;
    do {
        if (std::cin.fail()) {
            std::cout << "Veuillez entrer le numéro du niveau" << std::endl;
            std::cin.clear();
            std::cin.ignore(255, '\n');
        }
        std::cout << "Niveau n°";
        std::cin >> difficulty;
    } while (difficulty <=0 || difficulty >4);
    std::cout << std::endl;
    return difficulty;
}

void GameState::game_level(Playground &playground, const int difficulty, const int board_size)
{
    switch (difficulty)
    {
        case 1 : break;
        case 2 : 
            playground.random_wall(static_cast<int>(board_size/5));
            break;
        case 3 : 
            playground.custom_lvl();
            break;
        case 4 : 
            playground.custom_lvl();
            playground.random_wall(static_cast<int>(board_size/5));
            break;
        default: break;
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
    game_level(playground, select_difficulty(), size);
    playground.draw_food();

    int middle{static_cast<int>(size/2)};
    int lenght{3};
    snake = Snake {{middle, lenght+2}, lenght, Direction::RIGHT};
}

int GameState::select_controls()
{
    int mode{};

    std::cout << "Choisissez votre mode de contrôles :\n";
    std::cout << "1. Flèches\n";
    std::cout << "2. zqsd \n" << std::endl;
    do {
        if (std::cin.fail()) {
            std::cout << "Veuillez entrer le numéro de l'option choisie" << std::endl;
            std::cin.clear();
            std::cin.ignore(255, '\n');
        }
        std::cout << "Mode n°";
        std::cin >> mode;
    } while (mode <=0 || mode >2);
    std::cout << std::endl;
    return mode;
}