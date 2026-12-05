// ******************
// Lower Bound Search - TC(O(log n)) - SC(O(1)) - Vector should be sorted
// ******************

// Case1: Primitive Data Type - int, float, double, char, string
vector<int> a = {1, 2, 3, 4, 5, 6, 7, 8, 9};
int target = 5;
auto itr = lower_bound(a.begin(), a.end(), target);


// Case2: Complex Data Type - vector, pair, struct, class
bool comp(const vector<int>& a, int target) {
    return a[0] < target; // Compare the first element of the vector with the target
}

vector<vector<int>> a = {{1, 2}, {3, 4}, {5, 6}, {7, 8}};
int target = 5;
auto itr = lower_bound(a.begin(), a.end(), target, comp);

// getting index of the lower bound
int index = distance(a.begin(), itr);