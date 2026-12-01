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
    notRevealed = 0;
    minRaise = ante;
    currentBet = 0;
    pot = 0;

}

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

int Game::playersActive() const {
    int playersActive = 0;
    for (int i = 0; i < numPlayers; i++){
        if (players[i].isActive()){
            playersActive++;
        }
    }
    return playersActive;
}

bool Game::anyoneAllIn() const {
    for (int i = 0; i < numPlayers; i++){
        if(players[i].isAllIn()){
            return true;
        }
    }
    return false;
}

void Game::startGame() {
    gameDeck.reset();
    gameDeck.shuffle();

}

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
        notRevealed++;
    }
}

void Game::showTable() const{
    cout << "Community cards on table: " << endl;
    for(int i = 5; i > notRevealed; i--){
        cout << community[i-1] << endl;
          
    }
    for(int i = 5; i > 5-notRevealed; i--){
        cout << "???" << endl;
    }
    cout << "Pot: " << pot << " chips" << endl;
}





