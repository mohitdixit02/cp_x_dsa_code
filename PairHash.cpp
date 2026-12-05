using namespace std;

// Using Pair as a key in unordered_map requires a custom hash function. The following struct defines a hash function for pairs of any types T1 and T2.
struct PairHash {
    template <class T1, class T2>
    std::size_t operator () (const pair<T1, T2>& p) const {
        auto h1 = hash<T1>{}(p.first);
        auto h2 = hash<T2>{}(p.second);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

unordered_map<pair<int, int>, string, PairHash> my_map;

my_map[{10, -5}] = "Player1";
my_map[{25, 80}] = "Player2";
