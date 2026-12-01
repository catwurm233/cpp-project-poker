#include <iostream>
#include <cstdlib>
#include <ctime>
#include "game.hpp"

using namespace std;

int main(){
    srand(time(0));
    Game game;
    game.playGame();
}