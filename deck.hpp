#ifndef deckhpp
#define deckhpp
#include <iostream>
#include "card.hpp"


class Deck {
    private:
        Card cards[52];
        int numCards;
    public:
        Deck();        
        bool addCard(const Card& c);
        Card drawTopCard();
        bool isEmpty() const;
        void shuffle();
        void reset();
        int size() const; 
        void printDeck() const;
};

#endif