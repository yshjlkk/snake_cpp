#include <iostream>
#include <random>

#include "Food.hpp"

Position spawnFood(const Grid& grid, const Snake& snake) {


    // verif des cases dispo :
    int availableCells = (grid.width - 2) * (grid.height - 2);

    if (snake.body.size() >= availableCells) {
        return {-1, -1};
    }

    // generer un nb aléatoire
    static std::random_device rd;
    static std::mt19937 gen(rd());

    // une position à l'intérieur des murs
    std::uniform_int_distribution<> randomX(1, grid.width - 2);
    std::uniform_int_distribution<> randomY(1, grid.height - 2);

    Position food;

    bool isOccupied;

    do {
        food.x = randomX(gen);
        food.y = randomY(gen);

        isOccupied = false;

        // nourriture pas sur le serpend
        for (int i = 0; i < snake.body.size(); i++) {

            if (samePosition(food, snake.body[i])) {
                isOccupied = true;
                break;
            }
        }

    } while (isOccupied);

    return food;
}