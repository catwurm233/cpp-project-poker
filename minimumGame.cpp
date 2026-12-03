#include <iostream>
#include "minimumGame.hpp"
#include "handvalue.hpp"

using namespace std;

minimumGame::minimumGame() {
    numPlayers = 0;
}

// Shuffle, give each player 2 cards, then draw the 5 community cards
void minimumGame::deal() {
    deck.reset();
    deck.shuffle();

    for (int i = 0; i < numPlayers; i++) {
        holeCards[i] = Hand();               // clear any old cards
    }
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < numPlayers; i++) {
            holeCards[i].addCard(deck.drawTopCard());
        }
    }
    for (int i = 0; i < 5; i++) {
        community[i] = deck.drawTopCard();
    }
}

void minimumGame::showCards() const {
    cout << endl << "Community cards: ";
    for (int i = 0; i < 5; i++) {
        cout << "[" << community[i] << "] ";
    }
    cout << endl << endl;

    for (int i = 0; i < numPlayers; i++) {
        cout << "Player " << i + 1 << ": ";
        holeCards[i].printHand();
    }
}

// Builds each player's 7-card hand, finds the best, and prints the winner(s)
void minimumGame::showWinners() const {
    HandValue values[minimumMaxPlayers];
    HandValue best;
    cout << endl;

    for (int i = 0; i < numPlayers; i++) {
        Hand full = holeCards[i];
        for (int j = 0; j < 5; j++) {
            full.addCard(community[j]);
        }
        values[i] = full.evaluate();
        cout << "Player " << i + 1 << " has " << toString(values[i].rank) << endl;

        if (i == 0 || values[i] > best) {
            best = values[i];
        }
    }

    cout << endl;
    for (int i = 0; i < numPlayers; i++) {
        if (values[i] == best) {
            cout << "Player " << i + 1 << " wins!" << endl;   // ties print more than one
        }
    }
}

void minimumGame::play() {
    cout << "Minimum viable poker (no betting)" << endl;
    cout << "Enter number of players (2 - " << minimumMaxPlayers << "): ";
    cin >> numPlayers;
    while (numPlayers < 2 || numPlayers > minimumMaxPlayers) {
        cout << "Enter a number from 2 to " << minimumMaxPlayers << ": ";
        cin >> numPlayers;
    }

    deal();
    showCards();
    showWinners();
}