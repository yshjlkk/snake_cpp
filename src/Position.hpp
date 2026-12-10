#pragma once

struct Position {
    int x; // colonnes
    int y; // lignes
};

// colision
inline bool samePosition(Position a, Position b) {
    return a.x == b.x && a.y == b.y;
}

