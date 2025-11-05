#ifndef GAME_H
#define GAME_H

#include "Snake.h"
#include "Food.h"
#include <iostream>
#include <conio.h>
#include <windows.h>

class Game {
private:
    Snake* snake;
    Food* food;
    int width;
    int height;
    int score;
    bool gameOver;
    HANDLE hConsole;
    
    void setCursorPosition(int x, int y) {
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(hConsole, coord);
    }
    
    void hideCursor() {
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hConsole, &cursorInfo);
        cursorInfo.bVisible = false;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }
    
public:
    Game(int w = 20, int h = 17) 
        : width(w), height(h), score(0), gameOver(false) {
        snake = new Snake(width, height);
        food = new Food(width, height);
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        hideCursor();
    }
    
    ~Game() {
        delete snake;
        delete food;
    }
    
    void handleInput() {
        if (_kbhit()) {
            int ch = _getch();
            
            // Check if it's a special key (arrow keys return 224 or 0 first)
            if (ch == 0 || ch == 224) {
                ch = _getch(); // Get the actual arrow key code
                
                switch(ch) {
                    case 72: // UP arrow
                        snake->setDirection(UP);
                        break;
                    case 80: // DOWN arrow
                        snake->setDirection(DOWN);
                        break;
                    case 75: // LEFT arrow
                        snake->setDirection(LEFT);
                        break;
                    case 77: // RIGHT arrow
                        snake->setDirection(RIGHT);
                        break;
                }
            } else {
                // Regular keys (WASD and X)
                switch (ch) {
                    case 'w':
                    case 'W':
                        snake->setDirection(UP);
                        break;
                    case 's':
                    case 'S':
                        snake->setDirection(DOWN);
                        break;
                    case 'a':
                    case 'A':
                        snake->setDirection(LEFT);
                        break;
                    case 'd':
                    case 'D':
                        snake->setDirection(RIGHT);
                        break;
                    case 'x':
                    case 'X':
                        gameOver = true;
                        break;
                }
            }
        }
    }
    
    void update() {
        snake->move();
        
        if (snake->getHead() == food->getPosition()) {
            score += 10;
            snake->grow();
            food->spawn();
        }
        
        if (snake->checkSelfCollision()) {
            gameOver = true;
        }
    }
    
    void render() {
        setCursorPosition(0, 0);
        
        // Top wall
        for (int i = 0; i < width + 2; i++)
            std::cout << "#";
        std::cout << std::endl;
        
        // Game area
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (j == 0)
                    std::cout << "#";
                
                Point current(j, i);
                
                if (current == snake->getHead()) {
                    std::cout << snake->getHeadSymbol();
                } else if (current == food->getPosition()) {
                    std::cout << food->getSymbol();
                } else {
                    bool isBody = false;
                    for (const auto& segment : snake->getBody()) {
                        if (current == segment) {
                            std::cout << snake->getBodySymbol();
                            isBody = true;
                            break;
                        }
                    }
                    if (!isBody) std::cout << " ";
                }
                
                if (j == width - 1)
                    std::cout << "#";
            }
            std::cout << std::endl;
        }
        
        // Bottom wall
        for (int i = 0; i < width + 2; i++)
            std::cout << "#";
        std::cout << std::endl;
        
        std::cout << "Score: " << score << "  " << std::endl;
        std::cout << "Controls: Arrow Keys or WASD, X to exit  " << std::endl;
    }
    
    bool isGameOver() const {
        return gameOver;
    }
    
    int getScore() const {
        return score;
    }
    
    void run() {
        while (!isGameOver()) {
            render();
            handleInput();
            update();
            Sleep(100);
        }
        
        std::cout << "\nGame Over! Final Score: " << getScore() << std::endl;
    }
};

#endif
