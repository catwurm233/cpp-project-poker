#ifndef handhpp
#define handhpp
#include "card.hpp"
#include "handvalue.hpp"

class Hand {
    private:
        Card cards[7];
        int cardCount = 0;

    public:
        
        void addCard(const Card& c);
        void printHand() const;
        bool isEmpty() const;

        bool operator<(const Hand& other) const;
        bool operator>(const Hand& other) const;
        bool operator==(const Hand& other) const;

        HandValue evaluate() const; // evaluate the hand of 7 cards and return the best hand value  
        int hasRankCount (const int *count, int excludedRank, int minimumCount) const;
};
#endif //handhpp 