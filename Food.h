#ifndef FOOD_H
#define FOOD_H

#include "Point.h"
#include <cstdlib>

class Food {
private:
    Point position;
    int boardWidth;
    int boardHeight;
    
public:
    Food(int width, int height) : boardWidth(width), boardHeight(height) {
        spawn();
    }
    
    void spawn() {
        position.x = rand() % boardWidth;
        position.y = rand() % boardHeight;
    }
    
    Point getPosition() const {
        return position;
    }
    
    char getSymbol() const {
        return '*';
    }
};

#endif
