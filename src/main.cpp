#include <chrono>
#include <iostream>
#include <thread>


#include "Position.hpp"
#include "Grid.hpp"
#include "Snake.hpp"
#include "Display.hpp"

#include <terminal_ctrl.hpp>

// int main() {
//     // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
//     // Ce mode raw est automatiquement désactivé à la fin du programme
//     terminal_ctrl::RawModeGuard raw_mode {};
//     terminal_ctrl::save_default_attributes();

//     // Cache le curseur pour éviter les clignotements pendant le redessin.
//     terminal_ctrl::set_cursor_visibility(false);

//     bool running {true};

//     while (running) {
//         // Efface l'écran et replace le curseur en haut à gauche
//         terminal_ctrl::clear_screen();
//         terminal_ctrl::set_cursor_position(1, 1);

//         std::cout << "Snake template\n";
//         std::cout << "Appuyez sur Echap pour quitter\n";

//         // Vide toutes les touches en attente sans bloquer la boucle de jeu
//         while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
//             if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
//                 running = false;
//             }
//         }

//         // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
//         std::this_thread::sleep_for(std::chrono::milliseconds(100));
//     }

//     terminal_ctrl::restore_default_attributes();
//     // Restaure le curseur et efface l'écran avant de quitter
//     terminal_ctrl::set_cursor_visibility(true);
//     terminal_ctrl::clear_screen();
// }





// int main() {

    // Position a {3, 5};
    // Position b {3, 5};
    // Position c {3, 4};

    // if (samePosition(a, b)) {
    //     std::cout << "a et b sur la meme case\n";
    // }

    // if (!samePosition(a, c)) {
    //     std::cout << "a et b pas mm cases \n";
    // }


    // Grid grid {15, 15};
    // Position p {0, 5};

    // if (grid.isWall(p)) {
    //     std::cout << "C'est un mur !\n";
    // }



// int main() {
//     Snake snake;

//     initSnake(snake, {7, 7}, 3);

//     for (int i = 0; i < snake.body.size(); i++) {
//         std::cout << snake.body[i].x << ", "
//                   << snake.body[i].y << "\n";
//     }

//     std::cout << "Score : " << snake.score << "\n";

//     return 0;
// }



// int main() {
//     Snake snake;

//     initSnake(snake, {7, 7}, 3);

//     std::cout << "Avant déplacement :\n";

//     for (int i = 0; i < snake.body.size(); i++) {
//         std::cout << snake.body[i].x << ", "
//                   << snake.body[i].y << "\n";
//     }

//     moveSnake(snake);

//     std::cout << "\nAprès déplacement :\n";

//     for (int i = 0; i < snake.body.size(); i++) {
//         std::cout << snake.body[i].x << ", "
//                   << snake.body[i].y << "\n";
//     }

//     return 0;
// }



// int main() {

//     Snake snake;

//     initSnake(snake, {7, 7}, 3);

//     std::cout << "Collision : "
//               << checkCollision(snake) << "\n";

//     //pr verif la collision
//     snake.body[2] = snake.body[0];

//     std::cout << "Collision après modification : "
//               << checkCollision(snake) << "\n";

//     return 0;
// }



int main() {

    Grid grid {15, 15};

    Snake snake;
    initSnake(snake, {7, 7}, 3);

    std::cout << "position initiale :\n";
    draw(grid, snake);

    std::cout << "\ntest vers la droite :\n";
    moveSnake(snake);
    draw(grid, snake);

    std::cout << "\ntest vers le haut :\n";
    changeDirection(snake, UP);
    moveSnake(snake);
    draw(grid, snake);

    return 0;
}