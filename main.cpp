#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <string>
#include <vector>
#include <ctime>

#include "card.hpp"
#include "deck.hpp"
#include "hand.hpp"
#include "handvalue.hpp"
#include "player.hpp"
#include "game.hpp"

using namespace std;

int main(){
    srand(time(0));
    Deck test;
    test.printDeck();
    test.shuffle();
    test.printDeck();
}