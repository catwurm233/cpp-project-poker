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
        cout << "[" << handCards[i] << "] ";
    }
    cout << endl;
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
    int tempCount[14] = {};
    int kickerIndex = 1;
    int consec = 0;
    int bigstraightrank = 0;
    bool sameSuit = true;
    int straightSuit = 0;
    int suitcard = 0;
    bool hasstraight = false;
    bool has3ofakind = false;
    int threeRank = 0;
    int suitCount[4] = {};
    int suit = 0;
    int maxSuitCount = 0;
    HandValue result;

    for (int i = 0; i < cardCount; i ++) {
        ranks[i] = handCards[i].getrank();
        suits[i] = handCards[i].getsuit();
        count[handCards[i].getrank()]++;
    }

    for (int i = 0; i <= 13; i ++) {
        tempCount[i] = count[i];
    }

    for (int i = 13; i >= 1; i --) {
        if (count[i-1] >= 1 && count[i] >= 1){
            consec++;
            if (i > bigstraightrank) {
                bigstraightrank = i;
            }
        }
        else {
            consec = 0;
            bigstraightrank = 0;
        }
        if (consec == 4) {
            for (int j = 0; j < 3; j ++) {
                if (count[bigstraightrank - j] == 1) {
                    suitcard = bigstraightrank - j;
                    break;
                }
            }
            for (int j = 0; j < cardCount; j ++) {
                if (handCards[j].getrank() == suitcard) {
                    straightSuit = handCards[j].getsuit();
                }
            }
            sameSuit = true;
            for (int j = bigstraightrank; j > bigstraightrank - 5; j --) {
                bool found = false;
                for (int k = 0; k < cardCount; k ++) {
                    if (handCards[k].getrank() == j && handCards[k].getsuit() == straightSuit) {
                        found = true;
                    }
                }
                if (found == false) {
                sameSuit = false;
                }    
            }                
            if (sameSuit) {
                result.rank = 8;
                result.tiebreakers[0] = bigstraightrank;
                return result;
            } // straight flush
            else {
                hasstraight = true;
            }
        }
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
                threeRank = i;
                has3ofakind = true;
            }
        }
    }

    for (int i = 0; i < cardCount; i ++) {
        suitCount[handCards[i].getsuit()] ++;
    }

    for (int i = 0; i < 4; i ++) {
        if (suitCount[i] > maxSuitCount) {
            maxSuitCount = suitCount[i];
            suit = i;
        }
    }

    if (maxSuitCount >= 5) {
        result.rank = 5;

    for (int i = 13; i >= 1; i --) {
        if (count[i] >= 1) {
            for (int j = 0; j < cardCount; j ++) {
                if (kickerIndex == 5) {
                    break;
                }
                if (handCards[j].getsuit() == suit && handCards[j].getrank() == i) {
                    result.tiebreakers[kickerIndex - 1] = handCards[j].getrank();
                    kickerIndex ++;
                }
            }
        }
    }
        return result;
    } // flush 

    if (hasstraight) {
        result.rank = 4;
        result.tiebreakers[0] = bigstraightrank;
        return result;
    } // straight

    if (has3ofakind) {
        result.rank = 3;
        result.tiebreakers[0] = threeRank;
        while (kickerIndex <= 2) {
            int kicker = hasRankCount(tempCount, threeRank, 1);
            if (kicker == 0) {
                break;
            }
            result.tiebreakers[kickerIndex] = kicker;
            kickerIndex ++;
            tempCount[kicker]--;
        }
        return result;
    } // 3 of a kind

    for (int i = 0; i <= 13; i ++) {
        tempCount[i] = count[i];
    }

    for (int i = 13; i >= 1; i --) {
        if (tempCount[i] == 2) {
            kickerIndex = 1;
            result.tiebreakers[0] = i;
            tempCount[i]-= 2;
            int kicker = hasRankCount(tempCount, i, 2);
            if(kicker >= 1) {
                result.rank = 2;
                result.tiebreakers[1] = kicker;
                tempCount[kicker]-= 2;
                int secondkicker = hasRankCount(tempCount, i, 1);
                result.tiebreakers[2] = secondkicker;
                return result;
            } // two pairs
            else {
                result.rank = 1;
                while (kickerIndex <= 3) {
                    int kicker = hasRankCount(tempCount, i, 1);
                    if (kicker == 0) {
                        break;
                    }
                    result.tiebreakers[kickerIndex] = kicker;
                    kickerIndex ++;
                    tempCount[kicker]--;
                }
                return result;
            } // pair
        }
    }
    result.rank = 0;
    kickerIndex = 0;
    while (kickerIndex < 5) {
        int kicker = hasRankCount(count, 0 ,1);
        if (kicker == 0) {
            break;
        }
        result.tiebreakers[kickerIndex] = kicker;
        kickerIndex ++;
        count[kicker]--;
    } //high card
    return result;
}



