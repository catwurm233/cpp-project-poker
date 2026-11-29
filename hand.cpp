#include "hand.hpp"
#include <iostream>
#include <string>
using namespace std;

void Hand::addCard(const Card &c) {
    if (cardCount < 7) {
        handCards[cardCount] = c;
        cardCount ++;
    }
}

void Hand::printHand() const {
    for (int i = 0; i < cardCount; i ++) {
        cout << handCards[i];
    }
}

bool Hand::isEmpty() const {
    return cardCount == 0;
}

bool Hand::operator<(const Hand &other) const {
    return evaluate() < other.evaluate();
}

bool Hand::operator>(const Hand &other) const {
    return other < *this;
}

bool Hand::operator==(const Hand &other) const {
    return evaluate() == other.evaluate();
}

HandValue Hand::evaluate() const {
    int ranks[7];
    int suits[7];
    int count[14] = {};
    int kickerIndex = 1;
    int handIndex = 0;
    HandValue result;

    for (int i = 0; i < cardCount; i ++) {
        ranks[i] = handCards[i].getrank();
        suits[i] = handCards[i].getsuit();
        count[handCards[i].getrank()]++;
    }
    while (handIndex < 5) {
    for (int i = 13; i >= 1; i --) {
        if (count[i] == 4) {
            handIndex += 4;
            result.rank = 7;
            result.tiebreakers[0] = i;
            for (int j = 13; j >= 1; j --) {
                if (count[j] == 1) {
                    result.tiebreakers[1] = j;
                    handIndex += 1;
                    break;
                }
            }
            return result;
        } // four of a kind 

        if (count[i] == 3) {
            handIndex += 3;
            result.tiebreakers[0] = i;
            for (int j = 13; j >= 1; j --) {
                if (count[j] == 2) {
                    result.tiebreakers[1] = j;
                    result.rank = 6;
                    handIndex += 2;
                } // full house
                else if (count[j] == 1) {
                    result.tiebreakers[kickerIndex] = j;
                    kickerIndex ++;
                    result.rank = 3;
                    handIndex += 1;
                } // 3 of a kind
            }
            kickerIndex = 1;
        }
    }
}
}



