#include "game.h"

enum class GameState{Menu, Playing, Score, Exiting};
int main(){
    Game Game;
    return Game.run();
}