#pragma once
#include "Position.hpp"

struct Grid {
    int width;
    int height;

    //hors grid
    bool isWall(Position p) const {
        return p.x == 0 || p.y == 0 || p.x >= width - 1 || p.y >= height - 1;
    }
};

