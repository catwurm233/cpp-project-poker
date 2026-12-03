#ifndef gamehpp
#define gamehpp

#include "deck.hpp"
#include "hand.hpp"
#include "player.hpp"
#include <string>

const int maxPlayers = 6;
const int ante = 5;

class Game {
private:
    Deck gameDeck;
    Player players[maxPlayers];  //maximum of 6 players
    bool acted[maxPlayers];
    int numPlayers;  //number of players
    Card community[5];
    int revealed;  //number of community cards revealed
    int minRaise;  //minimum possible raise
    int currentBet; //bet amount from each player needed to stay in
    int pot;  // 1 main pot



    //Setup
    bool addPlayer(const std::string& name, int chips);

    //Helpers
    int playersActive() const;
    int playersWhoCanPay() const;
    bool anyoneAllIn() const;
    int maxBet() const;

    //Game flow
    void playHand();
    void startHand();
    void dealHole();
    void dealCommunity();
    void revealCards(int count); // reveals "count" number of cards 
    void showTable() const;

    //Betting
	void startBettingRound();
	bool needsToAct(int seat) const; // if player needs to bet 
	void bettingRound();
	void takeTurn(int seat);          // menu: fold, check/call, bet/raise
	void placeBet(int seat, int amount); // player bets amount, updates pot and currentBet

    //End
    HandValue evaluateHand(int seat) const;  // best 5 of the 7 cards
	void awardPot();

public:
    Game();
	void playGame();
};


#endif 