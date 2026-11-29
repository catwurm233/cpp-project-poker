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

// Function: Add card to main deck if card is valid and deck is not full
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

//Function: Returns card at top of deck, remove it from deck
Card Deck::drawTopCard() {
    if (numCards < 1){
        cout << "Error, no cards in deck" << endl;
        return Card(-1,-1);
    }
    numCards--;
    return cards[numCards];
}

//Function: Checks if deck is empty. True = empty, false = not empty
bool Deck::isEmpty() const {
    if(numCards > 0){
        return false;
    }else{
        return true;
    }
}

//Function: Shuffles current deck by switching top card position with random card in deck, repeat for all cards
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

//Function: Resets deck to original full form, exact same logic as deck constructor
void Deck::reset() {
    numCards = 0;
    for (int s = 0; s < 4; s++){
        for (int r = 1; r < 14; r++){
            cards[numCards] = Card(r,s);
            numCards++;
        }
    }
}

// Function: Prints all cards in deck number 1 through 52 with 1 as top of deck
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
