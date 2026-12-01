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
    int numPlayers;  //# of players
    Card community[5];
    int notRevealed;  //# of community cards unrevealed
    int minRaise;  //minimum possible raise
    int currentBet; //bet amount from each player needed to stay in
    int pot;  // 1 main pot



public:

    Game();
    bool addPlayer(const string& name, int chips);
    int playersActive() const;
    bool anyoneAllIn() const;

    void startGame();
    void dealHole();
    void dealCommunity();
    void showTable() const;

	void startBettingRound();
	bool needsToAct(int seat) const;
	void bettingRound();
	void takeTurn(int seat);          // menu: fold, check/call, bet/raise
	void placeBet(int seat, int amount);

    HandValue evaluateHand(int seat) const;  // best 5 of the 7 cards
	void awardPot();

    Game();
	bool addPlayer(const std::string& name, int chips);
	void playHand();
};


#endif 