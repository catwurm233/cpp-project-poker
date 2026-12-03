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
        if(players[i].getChips() >= ante){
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

int Game::maxBet() const {
    int smallest = -1;   // -1 means "none found yet"
    for (int i = 0; i < numPlayers; i++){
        if (players[i].isActive()) {
            int most = players[i].getCurrentBet() + players[i].getChips();
            if (smallest == -1 || most < smallest) {
                smallest = most;
            }
        }
    }
    return smallest;
}

// GAME FLOW ------------------------------------------

void Game::dealHole(){
    for(int i = 0; i < numPlayers; i++){
        if (players[i].isActive()){
            players[i].dealHoleCard(gameDeck.drawTopCard());
            players[i].dealHoleCard(gameDeck.drawTopCard());
        }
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
    for(int i = revealed; i < 5; i++){
        cout << "[???]" << endl;
    }
    cout << "Pot: " << pot << " chips" << endl;
}

void Game::startHand(){
    gameDeck.reset();
    gameDeck.shuffle();
    pot = 0;
    revealed = 0;

    cout << endl << "NEW HAND" << endl;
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
    int total;
    cin >> total;
    if(total < 2){
        cout << "Not enough players to start the game" << endl;
    }else if (total > maxPlayers){
        cout << "Maximum " << maxPlayers << " players" << endl;
    }else{
        for (int i = 0; i < total; i++){
            cout << "Enter player " << i+1 << "'s name and chips" << endl;
            string playerName;
            int playerChips;
            cin >> playerName >> playerChips;
            addPlayer(playerName, playerChips);
        }
    }
    char again = 'y';
    while (again == 'y' && playersWhoCanPay() >= 2) {
        playHand();

        cout << endl << "Chip counts:" << endl;
        for (int i = 0; i < numPlayers; i++) {
            cout << "  " << players[i].getName() << ": " << players[i].getChips() << endl;
        }

        if (playersWhoCanPay() >= 2) {
            cout << "Play another hand? (y/n): ";
            cin >> again;
        }
    }
    cout << "Game over. Thanks for playing!" << endl;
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
    if (players[seat].getCurrentBet() < currentBet){
        return true;
    }
    return !acted[seat] && !anyoneAllIn();

}

void Game::bettingRound(){
    startBettingRound();
    int seat = 0;
    int skipped = 0;    // players in a row with nothing to do
    while (playersActive() > 1 && skipped < numPlayers) {
        if (needsToAct(seat)) {
            takeTurn(seat);
            skipped = 0;
        }
        else {
            skipped++;
        }
        seat = (seat + 1) % numPlayers;    // after the last player, back to 0
    }
}

void Game::takeTurn(int seat){
    int callAmount = currentBet - players[seat].getCurrentBet();
    int highest = maxBet();
    int lowest = currentBet + minRaise;
    if (lowest > highest){
        lowest = highest;
    }
    bool canRaise = !anyoneAllIn() && highest > currentBet;

    cout << endl << players[seat].getName() << "'s turn. Current bet: ";
    cout << currentBet << ", your chips: " << players[seat].getChips() << endl << "Your hole cards: ";
    players[seat].getHoleCards().printHand();
    showTable();
    cout << "Enter 0 to fold, -1 to ";
    if (callAmount == 0){
        cout << "check";
    }else{
        cout << "call";
    }
    cout << ", or enter new total betting amount with planned raise included (";
    cout << lowest << " to " << highest << "): ";
    while (true){
        int betAmount;
        cin >> betAmount;

        if (betAmount == 0) {
            players[seat].fold();
            cout << players[seat].getName() << " folds." << endl;
        }
        else if (betAmount == -1) {
            placeBet(seat, callAmount);
            cout << players[seat].getName() << " ";
            if(callAmount == 0){
                cout << "checks." << endl;
            }else{
                cout << "calls." << endl;
            }
        }
        else if (canRaise && betAmount >= lowest && betAmount <= highest){
            placeBet(seat, betAmount - players[seat].getCurrentBet());
            cout << players[seat].getName() << " bets " << betAmount << " chips this round." << endl;
        }
        else{
            cout << "Not a valid choice, try again: "; 
            continue;
        }
        break;
    }
    if (players[seat].isAllIn()) {
        cout << players[seat].getName() << " is all in! No more raises this hand." << endl;
    }
    acted[seat] = true;
}     

void Game::placeBet(int seat, int amount){
    pot += players[seat].commit(amount);   
    int total = players[seat].getCurrentBet();
    if (total > currentBet) {
        if (total - currentBet > minRaise) {
            minRaise = total - currentBet;
        }
        currentBet = total;
        for (int i = 0; i < numPlayers; i++) {
            acted[i] = false;
        }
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
    bool showdown = playersActive() > 1;
    bool winner[maxPlayers] = {};
    HandValue best;
    int numWinners = 0;

    if (showdown) {
        cout << endl << "--- Showdown ---" << endl;
        showTable();
    }

    for (int i = 0; i < numPlayers; i++) {
        if (!players[i].isActive()) {
            continue;                    // folded players cannot win
        }
        HandValue hv;                    // not needed if everyone else folded
        if (showdown) {
            hv = evaluateHand(i);
            cout << players[i].getName() << " has " << toString(hv.rank) << ": ";
            players[i].getHoleCards().printHand();
        }

        if (numWinners == 0 || hv > best) {
            for (int j = 0; j < i; j++) {
                winner[j] = false;       // earlier winners are beaten
            }
            winner[i] = true;
            best = hv;
            numWinners = 1;
        }
        else if (hv == best) {
            winner[i] = true;            // tie: share the pot
            numWinners++;
        }
    }

    if (numWinners == 0) {
        return;
    }

    // Split the pot. Any leftover chips go to the first winners in the array.
    int share = pot / numWinners;
    int leftover = pot % numWinners;
    for (int i = 0; i < numPlayers; i++) {
        if (winner[i]) {
            int amount = share;
            if (leftover > 0) {
                amount++;
                leftover--;
            }
            players[i].winChips(amount);
            cout << players[i].getName() << " wins " << amount << " chips!" << endl;
        }
    }
    pot = 0;
}



