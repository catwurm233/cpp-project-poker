#include "player.hpp"
#include <iostream>
#include <string>
using namespace std;

Player::Player() :
    name(""),
    holeCards(),
    chips(0),
    currentBet(0),
    totalInPot(0),
    folded(false),
    allIn(false) {}

Player::Player(const string& name, int startingChips) :
    name(name),
    holeCards(),
    chips(startingChips),
    currentBet(0),
    totalInPot(0),
    folded(false),
    allIn(false) {}

const string& Player::getName() const { // Do we want the name to be const?
    // cout << "Enter player name: "; // If we want to get the name from user input can't be const.
    // cin >> name;
    return name;
}

const Hand& Player::getHoleCards() const {
    return holeCards;
}
