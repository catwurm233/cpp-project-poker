#include "card.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "deck.hpp"
using namespace std;

// Default contructor: makes full deck of cards
Deck::Deck() {
    numCards = 0;
    for (int s = 0; s < 4; s++){
        for (int r = 1; r < 14; r++){
            cards[numCards] = Card(r,s);
            numCards++;
        }
    }
}
// Getter: returns number of cards
int Deck::size() const {
    return numCards;
}

// Function: Add card to main deck
bool Deck::addCard(const Card& c) {
    if(!c.isValid()){
        cout << "Error, card not valid" << endl;
        return false;
    }
    if(numCards>51){
        cout << "Cannot add card, deck full" << endl;
        return false;
    }
    cards[numCards] = c;
    numCards++;
    return true;
}

Card Deck::drawTopCard() {
    if (numCards < 1){
        cout << "Error, no cards in deck" << endl;
        return Card(-1,-1);
    }
    numCards--;
    return cards[numCards];
}

bool Deck::isEmpty() const {
    if(numCards > 0){
        return false;
    }else{
        return true;
    }
}

void Deck::shuffle() {
    if (numCards == 0){
        cout << "Error, cannot shuffle, no cards in deck" << endl;
    }else{
        for (int i = numCards; i > 0; i--){
            int randomSpot = (rand() % i);
            Card temp = cards[randomSpot];
            cards[randomSpot] = cards[i-1];
            cards[i-1] = temp;
        }
    }
}

void Deck::reset() {
    numCards = 0;
    for (int s = 0; s < 4; s++){
        for (int r = 1; r < 14; r++){
            cards[numCards] = Card(r,s);
            numCards++;
        }
    }
}

void Deck::printDeck() const {
    if(numCards == 0){
        cout << "Error, cannot print cards, deck empty" << endl;
    }else{
        cout << "Deck contents (top to bottom): " << endl;
        for (int i = numCards-1; i >= 0; i--){
            cout << abs(i-52) << ". " << cards[i] << endl;
        }
        cout << endl;
    }
}
