#ifndef handvaluehpp
#define handvaluehpp
#include <algorithm>

const char* const HandRank[] = {"HighCard", "Pair", "TwoPair", "ThreeOfAKind", "Straight", "Flush", "FullHouse", "FourOfAKind", "StraightFlush"};

inline const char* toString(int i) {
    return HandRank[i];
}

struct HandValue {
    int rank = 0;
    int tiebreakers[5] = {};
};


inline bool operator==(const HandValue& a, const HandValue& b) {
    return a.rank == b.rank && std::equal(a.tiebreakers, a.tiebreakers + 5, b.tiebreakers);
}

inline bool operator<(const HandValue& a, const HandValue& b) {
    if (a.rank != b.rank)
        return a.rank < b.rank;
    return std::lexicographical_compare(
        a.tiebreakers, a.tiebreakers + 5,
        b.tiebreakers, b.tiebreakers + 5);
}

inline bool operator!=(const HandValue& a, const HandValue& b) { 
    return !(a == b); 
}
inline bool operator>(const HandValue& a, const HandValue& b)  { 
    return b < a; 
}
inline bool operator<=(const HandValue& a, const HandValue& b) { 
    return !(b < a); 
}
inline bool operator>=(const HandValue& a, const HandValue& b) { 
    return !(a < b); 
}

#endif 