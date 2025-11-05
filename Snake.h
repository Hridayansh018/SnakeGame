#ifndef SNAKE_H
#define SNAKE_H

#include "Point.h"
#include <vector>

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

class Snake {
private:
    Point head;
    std::vector<Point> body;
    Direction direction;
    int boardWidth;
    int boardHeight;
    bool growing;
    
public:
    Snake(int width, int height) 
        : boardWidth(width), boardHeight(height), 
          direction(STOP), growing(false) {
        head = Point(width / 2, height / 2);
    }
    
    void setDirection(Direction dir) {
        // Prevent 180-degree turns
        if ((direction == LEFT && dir == RIGHT) || 
            (direction == RIGHT && dir == LEFT) ||
            (direction == UP && dir == DOWN) || 
            (direction == DOWN && dir == UP)) {
            return;
        }
        direction = dir;
    }
    
    Direction getDirection() const {
        return direction;
    }
    
    void move() {
        if (direction == STOP) return;
        
        // Add current head position to body
        body.insert(body.begin(), head);
        
        // Move head based on direction
        switch (direction) {
            case LEFT:  head.x--; break;
            case RIGHT: head.x++; break;
            case UP:    head.y--; break;
            case DOWN:  head.y++; break;
            default: break;
        }
        
        // Wrap around screen
        if (head.x >= boardWidth) head.x = 0;
        else if (head.x < 0) head.x = boardWidth - 1;
        if (head.y >= boardHeight) head.y = 0;
        else if (head.y < 0) head.y = boardHeight - 1;
        
        // Remove tail if not growing
        if (!growing && !body.empty()) {
            body.pop_back();
        }
        growing = false;
    }
    
    void grow() {
        growing = true;
    }
    
    Point getHead() const {
        return head;
    }
    
    const std::vector<Point>& getBody() const {
        return body;
    }
    
    bool checkSelfCollision() const {
        for (const auto& segment : body) {
            if (head == segment) {
                return true;
            }
        }
        return false;
    }
    
    char getHeadSymbol() const {
        return 'O';
    }
    
    char getBodySymbol() const {
        return 'o';
    }
};

#endif
