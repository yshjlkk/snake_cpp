
#pragma once

#include <vector>
#include "Grid.hpp"
#include "Snake.hpp"


std::vector<Position> spawnObstacles(
    const Grid& grid,
    const Snake& snake,
    Position food,
    int numberOfObstacles
);


bool checkObstacleCollision(
    const Snake& snake,
    const std::vector<Position>& obstacles
);
