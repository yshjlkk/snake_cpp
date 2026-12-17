
#pragma once
#include <iostream>
#include <vector>

#include "Display.hpp"
#include "Grid.hpp"
#include "Snake.hpp"
#include "Obstacle.hpp"


void draw(
    const Grid& grid,
    const Snake& snake,
    Position food,
    const std::vector<Position>& obstacles
) {

    // pr colonnes
    for (int y = 0; y < grid.height; y++) {

        // pr lignes
        for (int x = 0; x < grid.width; x++) {

            Position current {x, y};

            // murs
            if (grid.isWall(current)) {
                std::cout << "#";
            }
            else if (samePosition(current, snake.body[0])) {
                std::cout << "■";
            }

            // nourriture
            else if (samePosition(current, food)) {
                std::cout << "o";
            }





            // obstacles
            else {
                bool isObstacle = false;

                // obs sur la case?
                for (int i = 0; i < obstacles.size(); i++) {
                    if (samePosition(current, obstacles[i])) {
                        isObstacle = true;
                        break;
                    }
                }

                //affichage de l'obstacle
                if (isObstacle) {
                    std::cout << "X";
                }
                else {
                    bool isBody = false;

                    // partie du corps
                    for (int i = 1; i < snake.body.size(); i++) {
                        if (samePosition(current, snake.body[i])) {
                            isBody = true;
                            break;
                        }
                    }

                    //affichage du corps
                    if (isBody) {
                        std::cout << "▪";
                    }
                    else {
                        std::cout << " ";
                    }
                }
            }





        }

        std::cout << "\n";
    }
}
