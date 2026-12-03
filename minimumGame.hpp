#ifndef simplegamehpp
#define simplegamehpp

#include "deck.hpp"
#include "hand.hpp"
#include "card.hpp"

const int minimumMaxPlayers = 6; // Max number of players in minimum viable game

// Minimum game: no betting, everyone gets 2 cards, 5 community cards revealed immediately
class minimumGame {
private:
    Deck deck;
    Hand holeCards[minimumMaxPlayers];   
    Card community[5];                 
    int numPlayers;

    void deal();
    void showCards() const;
    void showWinners() const;

public:
    minimumGame();
    void play();
};

#endif