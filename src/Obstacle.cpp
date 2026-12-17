
#include <random>
#include "Obstacle.hpp"


//  generation obstacles aléatoires
std::vector<Position> spawnObstacles(
    const Grid& grid,
    const Snake& snake,
    Position food,
    int numberOfObstacles
) {
    std::vector<Position> obstacles;

    //nb aleatoires
    static std::random_device rd;
    static std::mt19937 gen(rd());

    // bord de la grille
    std::uniform_int_distribution<> randomX(1, grid.width - 2);
    std::uniform_int_distribution<> randomY(1, grid.height - 2);

    // nb d'obstacles
    while (obstacles.size() < numberOfObstacles) {

        Position obstacle {randomX(gen), randomY(gen)};

        // occupé par la nourriture
        bool occupied = samePosition(obstacle, food);

        // pas sur serpent
        for (int i = 0; i < snake.body.size(); i++) {
            if (samePosition(obstacle, snake.body[i])) {
                occupied = true;
                break;
            }
        }

        // rien ici
        for (int i = 0; i < obstacles.size(); i++) {
            if (samePosition(obstacle, obstacles[i])) {
                occupied = true;
                break;
            }
        }

        // libre -->
        if (!occupied) {
            obstacles.push_back(obstacle);
        }
    }

    return obstacles;
}


// serpent touche obstacle
bool checkObstacleCollision(
    const Snake& snake,
    const std::vector<Position>& obstacles
) {
    for (int i = 0; i < obstacles.size(); i++) {
        if (samePosition(snake.body[0], obstacles[i])) {
            return true;
        }
    }

    return false;
}
