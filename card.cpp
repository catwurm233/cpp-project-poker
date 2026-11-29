#include "card.hpp"
#include <iostream>
#include <string>
using namespace std;

//Default constructor creates Ace of Spades (necessary for potential empty deck constructor)
Card::Card() {
    rank = 1;
    suit = 3;
}

//Constructor: creates card of given rank and suit
Card::Card(int newRank, int newSuit) {
    rank = newRank;
    suit = newSuit; 
}

const string suitName[]  = {"Clubs", "Diamonds", "Hearts", "Spades"};
const string rankName[]  = {"", "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};

//Getter: returns rank
int Card::getrank() const {
    return rank;
}

//Getter: returns suit
int Card::getsuit() const {
    return suit;
}

//Function: checks if card is actually a real card
bool Card::isValid() const {
	if (rank < 1 || rank > 13 || suit < 0 || suit > 3) {
		cout << "Error, invalid card type." << endl;
		return false;
	}
	return true;
}

//Operator: allows for directly outputting a card in form "[Rank] of [Suit]"
ostream& operator<<(ostream& os, const Card& card) {
    os << rankName[card.rank] << " of " << suitName[card.suit];
    return os;
}

//Comparison operator: allows for comparing if 2 cards are equal (both rank and suit)
bool Card::operator==(const Card& other) const {
    return (rank == other.rank && suit == other.suit);
}

//Comparison operator: allows for comparing if current card is smaller than a the called card
bool Card::operator<(const Card& other) const {
    if (suit < other.suit) {
        return true;
    } else if (suit == other.suit) {
        return rank < other.rank;
    } else {
        return false;
    }
}

//Comparison operator: allows for comparing if the current card is larger than the called card
bool Card::operator>(const Card& other) const {
    if (suit > other.suit) {
        return true;
    } else if (suit == other.suit) {
        return rank > other.rank;
    } else {
        return false;
    }
}   
