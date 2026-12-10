#pragma once
#include <vector>
#include "Position.hpp"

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

// declaration!! & pour travailler direct dessus
void initSnake(Snake& snake, Position start, int size);

void moveSnake(Snake& snake);

bool checkCollision(const Snake& snake);

bool changeDirection(Snake& snake, Direction newDirection);