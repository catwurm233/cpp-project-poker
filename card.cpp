#include "card.hpp"
#include <iostream>
#include <string>
using namespace std;

Card::Card() {
    rank = 1;
    suit = 3;
}
Card::Card(int newRank, int newSuit) {
    rank = newRank;
    suit = newSuit; 
}

const string suitName[]  = {"Clubs", "Diamonds", "Hearts", "Spades"};
const string rankName[]  = {"", "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};

int Card::getrank() const {
    return rank;
}

int Card::getsuit() const {
    return suit;
}

bool Card::isValid() const {
	if (rank < 1 || rank > 13 || suit < 0 || suit > 3) {
		cout << "Error, invalid card type." << endl;
		return false;
	}
	return true;
}

bool Card::operator==(const Card& other) const {
    return (rank == other.rank && suit == other.suit);
}

ostream& operator<<(ostream& os, const Card& card) {
    os << rankName[card.rank] << " of " << suitName[card.suit];
    return os;
}

bool Card::operator<(const Card& other) const {
    if (suit < other.suit) {
        return true;
    } else if (suit == other.suit) {
        return rank < other.rank;
    } else {
        return false;
    }
}

bool Card::operator>(const Card& other) const {
    if (suit > other.suit) {
        return true;
    } else if (suit == other.suit) {
        return rank > other.rank;
    } else {
        return false;
    }
}   
