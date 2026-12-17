#pragma once
#include <vector>
#include "Position.hpp"
#include "Grid.hpp"

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct Snake {
    std::vector<Position> body;
    Direction direction;
    int score;
};



// declarations
void initSnake(Snake& snake, Position start, int size);

void moveSnake(Snake& snake, const Grid& grid, bool wrapAround);

bool checkSelfCollision(const Snake& snake);

bool changeDirection(Snake& snake, Direction newDirection);

bool eatFood(const Snake& snake, Position food);

bool checkWallCollision(const Snake& snake, const Grid& grid);