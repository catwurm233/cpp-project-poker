#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <string>
#include <ctime>

#include "card.hpp"
#include "deck.hpp"
#include "hand.hpp"
#include "handvalue.hpp"
#include "player.hpp"
#include "game.hpp"

using namespace std;

// Game constructor
Game::Game() {
    numPlayers = 0;
    revealed = 0;
    minRaise = ante;
    currentBet = 0;
    pot = 0;

}

// SETUP ---------------------------------------------------
bool Game::addPlayer(const string& name, int chips) {
    if(numPlayers > 5){
        cout << "Error, only 6 players allowed maximum" << endl;
        return false;
    }
    if(chips < ante){
        cout << "Error, provided chips do not reach minimum amount of " << ante << endl;
        return false;
    }
    players[numPlayers] = Player(name, chips);
    numPlayers++;
    return true;
}

// HELPERS -------------------------------------
int Game::playersActive() const {
    int playersActive = 0;
    for (int i = 0; i < numPlayers; i++){
        if (players[i].isActive()){
            playersActive++;
        }
    }
    return playersActive;
}

int Game::playersWhoCanPay() const{
    int playersWhoCanPay = 0;
    for (int i = 0; i < numPlayers; i++){
        if(players[i].getChips() > ante){
            playersWhoCanPay++;
        }
    }
    return playersWhoCanPay;
}

bool Game::anyoneAllIn() const {
    for (int i = 0; i < numPlayers; i++){
        if(players[i].isAllIn()){
            return true;
        }
    }
    return false;
}

// maybe maxbet function


// GAME FLOW ------------------------------------------

void Game::dealHole(){
    for(int i = 0; i < playersActive(); i++){
        players[i].dealHoleCard(gameDeck.drawTopCard());
        players[i].dealHoleCard(gameDeck.drawTopCard());
    }
}

void Game::dealCommunity(){
    gameDeck.drawTopCard();   // burn 1 card
    for(int i = 0; i < 5; i++){
        community[i] = gameDeck.drawTopCard();
    }
}

void Game::revealCards(int count) {
    revealed += count;
    showTable();
}

void Game::showTable() const{
    cout << "Community cards on table: " << endl;
    for(int i = 0; i < revealed; i++){
        cout << community[i] << endl;
    }
    for(int i = revealed-1; i < 5; i++){
        cout << "[???]" << endl;
    }
    cout << "Pot: " << pot << " chips" << endl;
}

void Game::startHand(){
    gameDeck.reset();
    gameDeck.shuffle();
    pot = 0;
    revealed = 0;

    cout << endl << "NEW ROUND" << endl;
    for (int i = 0; i < numPlayers; i++) {
        players[i].resetForNewHand();
        if (players[i].getChips() >= ante) {
            pot += players[i].commit(ante);
            cout << players[i].getName() << " pays the ante of " << ante << "." << endl;
        }
        else {
            players[i].fold();       // cannot pay, so sits out
            cout << players[i].getName() << " unable to pay ante of " << ante << ", folds" << endl;
        }
    }

    dealHole();
    dealCommunity();
}

// Begin game 
void Game::playGame(){
    cout << "Texas Hold'em poker, ante: " << ante << " chips" << endl;
    cout << "Enter number of players (2 - " << maxPlayers << "): " << endl;
    cin >> numPlayers;
    if(numPlayers < 2){
        cout << "Not enough players to start the game" << endl;
    }else if (numPlayers > maxPlayers){
        cout << "Maximum " << maxPlayers << " players" << endl;
    }else{
        for (int i = 0; i < numPlayers; i++){
            cout << "Enter player " << i+1 << "'s name and chips" << endl;
            string playerName;
            int playerChips;
            cin >> playerName >> playerChips;
            addPlayer(playerName, playerChips);
        }
    }
}

// Game flow
void Game::playHand(){
    startHand();

    cout << endl << "--- Pre-flop ---" << endl;
    showTable();
    bettingRound();

    // Stop early if everyone but one player has folded
    if (playersActive() > 1) {
        cout << endl << "--- Flop ---" << endl;
        revealCards(3);
        bettingRound();
    }
    if (playersActive() > 1) {
        cout << endl << "--- Turn ---" << endl;
        revealCards(1);
        bettingRound();
    }
    if (playersActive() > 1) {
        cout << endl << "--- River ---" << endl;
        revealCards(1);
        bettingRound();
    }

    awardPot();
}

// Betting
void Game::startBettingRound() {
	currentBet = 0;
	minRaise = ante;
	for (int i = 0; i < numPlayers; i++) {
		players[i].resetForNewRound();
		acted[i] = false;
	}
}

bool Game::needsToAct(int seat) const{
    if (!players[seat].isActive() || players[seat].isAllIn()) {
        return false;
    }

}

void Game::bettingRound(){
    startBettingRound();
    cout << "Starting betting round. Current bet: " << currentBet << ", minimum raise: " << minRaise << endl;
    while (true) {
        bool allActed = true;
        for (int i = 0; i < numPlayers; i++) {
            if (needsToAct(i) && !acted[i]) {
                allActed = false;
                break;
            }
        }
        if (allActed) {
            break;
        }

        for (int i = 0; i < numPlayers; i++) {
            if (needsToAct(i) && !acted[i]) {
                takeTurn(i);
                acted[i] = true;
            }
        }
    }

}

void Game::takeTurn(int seat){
    cout << players[seat].getName() << "'s turn. Current bet: " 
    << currentBet << ", your chips: " << players[seat].getChips() << endl;
    cout << "Your hole cards: ";
    players[seat].getHoleCards().printHand();
    cout << "Community cards: ";
    for (int i = 0; i < revealed; i++){
        cout << community[i] << " ";
    }
    cout << "How much would you like to bet? (0 to fold, -1 to check/call, or enter amount to raise): ";
    int betAmount;
    cin >> betAmount;
    if (betAmount == 0) {
        players[seat].fold();
    }
    else if (betAmount == -1) {
        int callAmount = currentBet - players[seat].getCurrentBet();
        if (callAmount > 0) {
            placeBet(seat, callAmount);
        }
    }
    else {
        placeBet(seat, betAmount);
    }
    cout << endl;
}     

void Game::placeBet(int seat, int amount){
    currentBet = amount;
    players[seat].commit(amount); // Player commits the amount to the pot
    pot += amount;
    cout << players[seat].getName() << " bets " << amount << " chips." << endl;
    cout << "Pot is now: " << pot << " chips." << endl;
    if (amount > minRaise) {
        minRaise = amount; // Update minimum raise if the bet is higher
    }
    
}


// End

HandValue Game::evaluateHand(int seat) const{
    Hand full = players[seat].getHoleCards();
    for (int i = 0; i < 5; i++) {
        full.addCard(community[i]);
    }
    return full.evaluate();
}  

void Game::awardPot(){
    for (int i = 0; i < numPlayers; i++) {
        if (players[i].isActive()) {
            HandValue hv = evaluateHand(i);
            cout << players[i].getName() << "'s hand: ";
            players[i].getHoleCards().printHand();
            cout << " with hand value: " << hv.rank << endl;
        }
    }
}



