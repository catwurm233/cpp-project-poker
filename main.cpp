#include <iostream>
#include <cstdlib>
#include <ctime>
#include "game.hpp"
#include "minimumGame.hpp"

using namespace std;

int main(){
    srand(time(0));
    cout << "Choose gamemode:" << endl;
    cout << "1. Minimum viable game" << endl;
    cout << "2. Full game" << endl;
    int choice;
    if (choice == 1){
        
    }
    else if (choice == 2){
        Game game;
        game.playGame();
    }
}