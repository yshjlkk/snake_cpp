#pragma once
#include "Snake.hpp"

void initSnake(Snake& snake, Position start, int size) {
    snake.direction = RIGHT;
    snake.score = 0;

    for (int i = 0; i < size; i++) {
        Position p;

        
        p.x = start.x - i; // ! serpent regarde vers la droite
        p.y = start.y;

        snake.body.push_back(p); // +element a fin de vector
    }
}


// deplacement
void moveSnake(Snake& snake, const Grid& grid, bool wrapAround) {

    // position actuelle
    Position newHead = snake.body[0];

    // nouvelle position selon la direction
    switch (snake.direction) {
        case UP:
            newHead.y--;
            break;

        case DOWN:
            newHead.y++;
            break;

        case LEFT:
            newHead.x--;
            break;

        case RIGHT:
            newHead.x++;
            break;
    }



    //mode sans mur --> traverse la grille
    
    if (wrapAround) {

        if (newHead.x <= 0) {
            newHead.x = grid.width - 2;
        }
        else if (newHead.x >= grid.width - 1) {
            newHead.x = 1;
        }

        if (newHead.y <= 0) {
            newHead.y = grid.height - 2;
        }
        else if (newHead.y >= grid.height - 1) {
            newHead.y = 1;
        }
    }



    // nouvelle tete
    snake.body.insert(snake.body.begin(), newHead);

    // pr supprimer le dernier element de la queue
    snake.body.pop_back();
}


// verif des colisions
bool checkSelfCollision(const Snake& snake) {

    //recup postion de la tete
    Position head = snake.body[0];

    // pour tout le corps
    for (int i = 1; i < snake.body.size(); i++) {

        // comparaison tête et corps
        if (samePosition(head, snake.body[i])) {
            return true;
        }
    }

    return false;
}




// changement possible?
bool changeDirection(Snake& snake, Direction newDirection) {

    if (snake.direction == RIGHT && newDirection == LEFT) {
        return false;
    }

    if (snake.direction == LEFT && newDirection == RIGHT) {
        return false;
    }

    if (snake.direction == UP && newDirection == DOWN) {
        return false;
    }

    if (snake.direction == DOWN && newDirection == UP) {
        return false;
    }

    // pr modifier la direction
    snake.direction = newDirection;

    return true;
}



// nourriture à graille
bool eatFood(const Snake& snake, Position food) {
    return samePosition(snake.body[0], food);
}


//collisions avec le mur 
bool checkWallCollision(const Snake& snake, const Grid& grid) {

    // recup position de la tete
    Position head = snake.body[0];

    return grid.isWall(head);
}