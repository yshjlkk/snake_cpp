
#pragma once

#include "Grid.hpp"
#include "Snake.hpp"
#include <vector>
#include "Obstacle.hpp"

void draw(
    const Grid& grid,
    const Snake& snake,
    Position food,
    const std::vector<Position>& obstacles
);