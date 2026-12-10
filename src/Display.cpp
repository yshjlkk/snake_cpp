#pragma once
#include <iostream>
#include "Display.hpp"

void draw(const Grid& grid, const Snake& snake) {

    // On parcourt chaque ligne
    for (int y = 0; y < grid.height; y++) {

        // On parcourt chaque colonne
        for (int x = 0; x < grid.width; x++) {

            Position current {x, y};

            // mur??
            if (grid.isWall(current)) {
                std::cout << "#";
            }

            // tete??
            else if (samePosition(current, snake.body[0])) {
                std::cout << "O";
            }

            else {

                bool isBody = false;

                // partie du corps?
                for (int i = 1; i < snake.body.size(); i++) {

                    if (samePosition(current, snake.body[i])) {
                        isBody = true;
                        break;
                    }
                }

                if (isBody) {
                    std::cout << "o";
                }
                else {
                    std::cout << " ";
                }
            }
        }

        std::cout << "\n";
    }
}
