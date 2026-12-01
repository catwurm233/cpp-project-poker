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

const string& Player::getName() const { 
    return name; // Set the name at the beginning of game (main)
}

const Hand& Player::getHoleCards() const { //
    return holeCards; // Assign the hole cards to the player (dealHoleCard)
}

int Player::getChips() const {
    return chips; // Checks amount of chips player has
}

int Player::getCurrentBet() const{
    return currentBet; // Return amount of chips player has bet in current round
}

int Player::getTotalInPot() const {
    return totalInPot; // Return total amount of chips player has bet in game
}

bool Player::hasFolded() const {
    return folded; // Check if player has folded
}

bool Player::isAllIn() const {
    return allIn; // Check if player is all in
}

bool Player::isActive() const {
    return !folded; // Check if player is active i.e. not folded
}

void Player::dealHoleCard(const Card& c) {
    holeCards.addCard(c); // Adds one hole card to player's hand
}

void Player::clearHoleCards() {
    holeCards = Hand(); // Reset player's cards between hands
}

int Player::commit(int amount) {
    if (amount > chips) {
        amount = chips; // If player must bet more than they have, they go all in
    }
    chips -= amount; // Remove the amount of chips committed from player total
    currentBet += amount; // Update current bet for this round
    totalInPot += amount; // Update total bet for this hand
    if (chips == 0) {
        allIn = true; // If player has no chips left, they are all in
    }
    return amount; // Return the amount of chips committed
}

void Player::fold() {
    folded = true; // Set player as folded
}

void Player::resetForNewRound() {
    currentBet = 0; // Reset current bet
}

void Player::winChips(int amount) {
    chips += amount;
}

void Player::resetForNewHand() {
    clearHoleCards();
    currentBet = 0;
    totalInPot = 0;
    folded = false;
    allIn = false;
}

ostream& operator<<(ostream& os, const Player& p) {
    os << "Player: " << p.name << ", Chips: " << p.chips << ", Current Bet: " <<
    p.currentBet << ", Total in Pot: " << p.totalInPot << ", Folded? : " <<
    (p.folded ? "Yes" : "No") << ", All In? : " << (p.allIn ? "Yes" : "No");
    return os; // Test output player information
}