#include "Game.h"
#include <ctime>

int main() {
    srand(static_cast<unsigned>(time(0)));
    
    Game game(20, 17);
    game.run();
    
    return 0;
}
