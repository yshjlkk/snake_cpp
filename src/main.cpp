#include <chrono>
#include <iostream>
#include <thread>
#include <vector>



#include "Position.hpp"
#include "Grid.hpp"
#include "Snake.hpp"
#include "Display.hpp"
#include "Food.hpp"
#include "Obstacle.hpp"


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

    // Grid grid {15, 15};

    // Snake snake;
    // initSnake(snake, {7, 7}, 3);

    // Position food = spawnFood(grid, snake);


    // //std::cout << "position initiale :\n";
    // draw(grid, snake, food);

    // std::cout << "\ntest vers la droite :\n";
    // moveSnake(snake);
    // draw(grid, snake, food);

    // std::cout << "\ntest vers le haut :\n";
    // changeDirection(snake, UP);
    // moveSnake(snake);
    // draw(grid, snake, food);

//     return 0;
// }




// int main() {


//     Grid grid {15, 15};

//     // init du serpent
//     Snake snake;
//     initSnake(snake, {13, 7}, 3);

//    // fais spawn le food
//    Position food {8, 7};

//     std::cout << "position initiale :\n";
//     draw(grid, snake, food);

//     std::cout << "\napres deplacement du serpent :\n";

//     // sauvegarde denière partie du serpent
//     Position oldTail = snake.body.back();

   
//     moveSnake(snake);

//         // test colision mur
//         if (checkWallCollision(snake, grid) || checkSelfCollision(snake)) {

//             std::cout << "T4AS TOUCHE LE MUR" << std::endl;

//         }
//         else {

//             // verif si serpent a mangé
//             if (eatFood(snake, food)) {

//                 snake.body.push_back(oldTail);
//                 snake.score++;

//                 food = spawnFood(grid, snake);
//             }

//             draw(grid, snake, food);

//             std::cout << "Score : " << snake.score << std::endl;
//         }


//     // a mangé?
//     if (eatFood(snake, food)) {

//         // restaure la queue r faire grandir
//         snake.body.push_back(oldTail);

//         // augmenter le score
//         snake.score++;

//         // nouvelle nourriture
//         food = spawnFood(grid, snake);
//     }

//     // resultat
//     draw(grid, snake, food);

//     std::cout << "Score : " << snake.score << std::endl;

//     return 0;
// }
















int main() {


    
    bool running = true;
    bool victory = false;


    while (running) {




         int choice;

    std::cout << "===================================" << std::endl;
    std::cout << "          ALICE'S SNAKE" << std::endl;
    std::cout << "===================================" << std::endl;


    
    // mode de jeu
    int gameMode;

    std::cout << "\nChoisis ton mode de jeu :" << std::endl;
    std::cout << "0 - freewin" << std::endl;
    std::cout << "1 - classique" << std::endl;
    std::cout << "2 - sans murs" << std::endl;
    std::cout << "3 - obstacles" << std::endl;

    // choix du mode
    while (true) {

        std::cout << "\nTon choix de mode : ";

        if (std::cin >> gameMode) {
            if (gameMode >= 0 && gameMode <= 3) {
                break;
            }
        }
        else {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
        }

        std::cout << "Choix impossible !" << std::endl;
    }








    int width;
    int height;

    if (gameMode == 0) {

        //freewin
        width = 15;
        height = 3;

        std::cout << "\nmode freewin : grille 15 x 3" << std::endl;

    }

    else {

        std::cout << "\nchoisis la taille de la grille :" << std::endl;
        std::cout << "0 - express (7 x 7)" << std::endl;
        std::cout << "1 - petite (15 x 15)" << std::endl;
        std::cout << "2 - moyenne (20 x 20)" << std::endl;
        std::cout << "3 - grande (30 x 30)" << std::endl;


    //choix de la taille
    while (true) {

        std::cout << "\nTon choix de taille : ";

        if (std::cin >> choice) {
            if (choice >= 0 && choice <= 3) {
                break;
            }
        }

            else {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }

            std::cout << "Choix impossible !" << std::endl;
        }



        if (choice == 0) {
            width = 7;
            height = 7;
        }
        else if (choice == 1) {
            width = 15;
            height = 15;
        }
        else if (choice == 2) {
            width = 20;
            height = 20;
        }
        else if (choice == 3) {
            width = 30;
            height = 30;
        }

    }


    
   





    int difficulty;

    std::cout << "\nchoisis la difficulté (vitesse) :" << std::endl;
    std::cout << "0 - ultraaaa lent" << std::endl;
    std::cout << "1 - lent" << std::endl;
    std::cout << "2 - normal" << std::endl;
    std::cout << "3 - rapide" << std::endl;


    // choix difficulté (vitesse)
    while (true) {

    std::cout << "\nTon choix de difficulté : ";

    if (std::cin >> difficulty) {
        if (difficulty >= 0 && difficulty <= 3) {
            break;
        }
    }

    else {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }

    std::cout << "Choix impossible !" << std::endl;
    }


    int moveDelay;

    if (difficulty == 0) {
        moveDelay = 350;
    }
    else if (difficulty == 1) {
        moveDelay = 250;
    }
    else if (difficulty == 2) {
        moveDelay = 150;
    }
    else if (difficulty == 3) {
        moveDelay = 80;
    }



    bool returnToMenu = false;
    bool replay = true;

    int finalScore = 0;
    Snake snake;

    while (replay && !returnToMenu && running) {

        snake.body.clear();
        snake.score = 0;

        bool quitGame = false;
        Grid grid {width, height};


        Position food;


        // placement init du serpent
        if (gameMode == 0) {
            initSnake(snake, {3, 1}, 3);
        }
        else {
            initSnake(snake, {width/2, height/2}, 3);
        }

        // nourriture
        if (gameMode == 0) {
            food = {4, 1};
        }
        else {
            food = spawnFood(grid, snake);
        }

        // placement des obstacles
        std::vector<Position> obstacles;

        if (gameMode == 3) {
            obstacles = spawnObstacles(grid, snake, food, 8);
        }
            
       

        


         



        // win condition
        if (food.x == -1) {
            std::cout << "VICTOIRE ! Grille remplie !" << std::endl;
            break;
        }






    // lecture direct du clavier
    {
        terminal_ctrl::RawModeGuard rawMode;

        int elapsed = 0;
        
        bool paused = false;

        terminal_ctrl::clear_screen(); // ecran propre
        terminal_ctrl::set_cursor_visibility(false); //cache le curseur
        draw(grid, snake, food, obstacles);

        while (true) {

            auto key = terminal_ctrl::get_key_non_blocking();

            if (key.has_value()) {

                if (key.value() == terminal_ctrl::KeyCode::KEY_UP) {
                    changeDirection(snake, UP);
                }
                else if (key.value() == terminal_ctrl::KeyCode::KEY_DOWN) {
                    changeDirection(snake, DOWN);
                }
                else if (key.value() == terminal_ctrl::KeyCode::KEY_LEFT) {
                    changeDirection(snake, LEFT);
                }
                else if (key.value() == terminal_ctrl::KeyCode::KEY_RIGHT) {
                    changeDirection(snake, RIGHT);
                }
                else if (key.value() == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                    break;
                }

                else if (key.value() == terminal_ctrl::KeyCode::KEY_p || key.value() == terminal_ctrl::KeyCode::KEY_P) {
                    paused = !paused;
                    elapsed = 0; // evite de bouger direct

                    if (paused) {
                        std::cout << "\n\n       === PAUSE ===" << std::endl;
                        std::cout << "appuie sur P pour reprendre" << std::endl;
                    }
                    else {
                        terminal_ctrl::set_cursor_position(1, 1);
                        draw(grid, snake, food, obstacles);
                        std::cout << "Score : " << snake.score << std::endl;
                    }
                }

                else if (key.value() == terminal_ctrl::KeyCode::KEY_m || key.value() == terminal_ctrl::KeyCode::KEY_M) {
                    returnToMenu = true;
                    break;
                }
                

            }
        

        // Si le jeu est en pause, on attend
        if (paused) {
            terminal_ctrl::sleep(10);
            continue;
        }




        // deplacement auto
        terminal_ctrl::sleep(10);
        elapsed += 10;

        if (elapsed >= moveDelay) {

            
           Position oldTail = snake.body.back();

                moveSnake(snake, grid, gameMode == 2);
                elapsed = 0;

                // verif les colisions 
                if ((gameMode != 2 && checkWallCollision(snake, grid))
                        || checkSelfCollision(snake)
                        || (gameMode == 3 && checkObstacleCollision(snake, obstacles))) {

                    std::cout << "====================" << std::endl;
                    std::cout << "    GAME OVER!!!" << std::endl;
                    std::cout << "====================" << std::endl;

                    std::cout << "score final : " << snake.score << std::endl;

                    break;
            }


                // a mangé?
                if (eatFood(snake, food)) {
                    snake.body.push_back(oldTail);
                    snake.score++;

                    // c'est gratuit
                    if (gameMode == 0) {
                        if (snake.score < 10) {
                            food = {snake.body[0].x + 1, 1};
                        }
                    }
                    else {
                        food = spawnFood(grid, snake);
                    }
                }



                // cond ez
                if (gameMode == 0 && snake.score == 10) {
                    victory = true;
                    break;
                }


                // win
                if (food.x == -1) {
                    terminal_ctrl::clear_screen();
                    std::cout << "VICTOIRE ! Grille remplie !" << std::endl;
                    std::cout << "Score final : " << snake.score << std::endl;
                    break;
                }

                terminal_ctrl::set_cursor_position(1, 1); // revient en haut a gauche sans effacer
                draw(grid, snake, food, obstacles);
                std::cout << "Score : " << snake.score << std::endl;

                

            }
        }
     } // fin de RawModeGuard


     // curseur revisible
    terminal_ctrl::set_cursor_visibility(true);

    finalScore = snake.score;

    // ecran final
    if (running && !returnToMenu) {

        terminal_ctrl::clear_screen();

        std::cout << "===================================" << std::endl;
        std::cout << "          ALICE'S SNAKE" << std::endl;
        std::cout << "===================================" << std::endl;

        if (victory) {
            std::cout << "\n       ez " << std::endl;
        }
        else {
            std::cout << "\n       GAME OVER!!!" << std::endl;
        }

        std::cout << "\n       SCORE FINAL : " << finalScore << std::endl;


        std::cout << "\nR - Rejouer" << std::endl;
        std::cout << "M - Retour à l'accueil" << std::endl;
        std::cout << "ECHAP - Quitter" << std::endl;

        terminal_ctrl::RawModeGuard rawMode;

        while (true) {

            auto key = terminal_ctrl::get_key_blocking();

            if (key == terminal_ctrl::KeyCode::KEY_r ||
                key == terminal_ctrl::KeyCode::KEY_R) {

                replay = true;
                break;
            }

            else if (key == terminal_ctrl::KeyCode::KEY_m ||
                    key == terminal_ctrl::KeyCode::KEY_M) {

                returnToMenu = true;
                break;
            }

            else if (key == terminal_ctrl::KeyCode::KEY_ESCAPE) {

                running = false;
                break;
            }
    }
}


    }



}

return 0;
    
}