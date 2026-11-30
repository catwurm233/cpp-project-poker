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

int Hand::hasRankCount(const int *count, int excludedRank, int minimumCount) const {
    for (int i = 13; i >= 1; i --) {
        if (i != excludedRank && count[i] >= minimumCount) {
            return i;
        }
    }
    return 0;
}

HandValue Hand::evaluate() const {
    int ranks[7];
    int suits[7];
    int count[14] = {};
    int kickerIndex = 1;
    HandValue result;

    for (int i = 0; i < cardCount; i ++) {
        ranks[i] = handCards[i].getrank();
        suits[i] = handCards[i].getsuit();
        count[handCards[i].getrank()]++;
    }
    for (int i = 13; i >= 1; i --) {
        if (count[i] == 4) {
            result.rank = 7;
            result.tiebreakers[0] = i;
            result.tiebreakers[1] = hasRankCount(count, i, 1);
            return result;
        } // four of a kind 

        if (count[i] == 3) {
            result.tiebreakers[0] = i;
            int pairRank = hasRankCount(count, i, 2);
            if (pairRank > 0) {
                result.rank = 6;
                result.tiebreakers[1] = pairRank;
                return result;
            } // full house
            else {
                result.rank = 3;
                while (kickerIndex <= 2) {
                    int kicker = hasRankCount(count, i, 1);
                    if (kicker == 0) {
                        break;
                    }
                    result.tiebreakers[kickerIndex] = kicker;
                    kickerIndex ++;
                    count[kicker]--;
                }
                return result;
            } // three of a kind
        }

        if (count[i] == 2) {
            kickerIndex = 1;
            result.tiebreakers[0] = i;
            count[i]-= 2;
            int kicker = hasRankCount(count, i, 2);
            if(kicker >= 1) {
                result.rank = 2;
                result.tiebreakers[1] = kicker;
                count[kicker]-= 2;
                int secondkicker = hasRankCount(count, i, 1);
                result.tiebreakers[2] = secondkicker;
                return result;
            } // two pairs
            else {
                result.rank = 1;
                while (kickerIndex <= 3) {
                    int kicker = hasRankCount(count, i, 1);
                    if (kicker == 0) {
                        break;
                    }
                    result.tiebreakers[kickerIndex] = kicker;
                    kickerIndex ++;
                    count[kicker]--;
                }
                return result;
            } // pair
        }
        result.rank = 0;
        kickerIndex = 0;
        while (kickerIndex <= 5) {
            int kicker = hasRankCount(count, i ,1);
            if (kicker == 0) {
                break;
            }
            result.tiebreakers[kickerIndex] = kicker;
            kickerIndex ++;
            count[kicker]--;
        }
    }
    return result;
}



