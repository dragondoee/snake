#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>
#include "playground.hpp"
#include "snake.hpp"
#include "gamestate.hpp"

terminal_ctrl::KeyCode key_up    {};
terminal_ctrl::KeyCode key_down  {};
terminal_ctrl::KeyCode key_left  {};
terminal_ctrl::KeyCode key_right {};

void controls(int mode)
{
    switch (mode)
    {
        case 1 : 
            key_up    = terminal_ctrl::KeyCode::KEY_UP;
            key_down  = terminal_ctrl::KeyCode::KEY_DOWN;
            key_left  = terminal_ctrl::KeyCode::KEY_LEFT;
            key_right = terminal_ctrl::KeyCode::KEY_RIGHT;
            break;
        case 2 : 
            key_up    = terminal_ctrl::KeyCode::KEY_z;
            key_down  = terminal_ctrl::KeyCode::KEY_s;
            key_left  = terminal_ctrl::KeyCode::KEY_q;
            key_right = terminal_ctrl::KeyCode::KEY_d;
            break;
        default: break;
    }
}

int main() {
    GameState game {};
    game.create_game();
    controls(game.select_controls());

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
        std::string_view default_color = ansi_code_from_color_code(terminal_ctrl::ColorCode::GREY);
        std::string_view red_color = ansi_code_from_color_code(terminal_ctrl::ColorCode::RED);

        std::cout << default_color << "Snake : Score (" << game.snake.score << ")\n" << default_color;

        // ---
        if (!game.gameover)
        {
            game.gameover = game.playground.snake_collider(game.snake);
            game.snake.move();
            game.playground.draw_snake(game.snake);
            game.playground.display();
        }
        else {
            std::cout << red_color << "\n - FIN DU JEU - SCORE TOTAL DE " << game.snake.score << "\n" << red_color;
        }
        // ---

        std::cout << default_color << "\nAppuyez sur Echap pour quitter \n" << default_color;

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }

            // Snake directions
            if (*key == key_up) {
                game.snake.set_direction(Direction::UP);
            } 
            else if (*key == key_down) {
                game.snake.set_direction(Direction::DOWN);
            } 
            else if (*key == key_left) {
                game.snake.set_direction(Direction::LEFT);
            } 
            else if (*key == key_right) {
                game.snake.set_direction(Direction::RIGHT);
            } 
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    return 0;
}