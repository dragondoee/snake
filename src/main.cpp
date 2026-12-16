#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>
#include "playground.hpp"
#include "snake.hpp"

int select_board()
{
    int board{};

    std::cout << "Bienvenue dans le jeu du Snake" << std::endl;
    std::cout << "Choisissez la taille du plateau :" << std::endl;
    std::cout << "1. Petit (15x15)" << std::endl;
    std::cout << "2. Moyen (20x20)" << std::endl;
    std::cout << "3. Grand (30x20)" << std::endl;
    do {
        if (std::cin.fail()) {
            std::cout << "Veuillez entrer le numéro du plateau" << std::endl;
            std::cin.clear();
            std::cin.ignore(255, '\n');
        }
        std::cout << "board size : ";
        std::cin >> board;
    } while (board <=0 || board >3);
    std::cout << std::endl;
    return board;
}

Playground init_game(int board)
{
    int size{};
    switch (board)
    {
        case 1:
            size = 15;
            break;
        case 2:
            size = 20;
            break;
        case 3:
            size = 30;
            break;
        default:
            size = 15;
            break;
    }
    Playground game {
        size, 
        size, 
        std::vector<std::vector<char>> (size, std::vector(size, '.'))
    };
    game.generate_walls();
    game.spawn_food();

    return game;
}

Snake init_snake()
{
    Snake snake {
        std::vector<Position> {{7, 5}, {7, 4}, {7, 3}}, 
        Direction::RIGHT, 
        0
    };
    return snake;
}

int main() {
    Playground game = init_game(select_board());
    Snake snake = init_snake();

    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    bool running {true};

    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Snake template\n";

        // ---
        game.display();
        // ---

        std::cout << "Appuyez sur Echap pour quitter\n";

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }

            // Snake directions
            if (*key == terminal_ctrl::KeyCode::KEY_UP) {
                snake.set_direction(Direction::UP);
            } 
            else if (*key == terminal_ctrl::KeyCode::KEY_DOWN) {
                snake.set_direction(Direction::DOWN);
            } 
            else if (*key == terminal_ctrl::KeyCode::KEY_LEFT) {
                snake.set_direction(Direction::LEFT);
            } 
            else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT) {
                snake.set_direction(Direction::RIGHT);
            } 
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}