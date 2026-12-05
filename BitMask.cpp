// BitMask implementation - DP

// mask is a integer that store the information of states in terms of its bits - act as visited array
int n;
vector<long long> dp(1 << n, -1); // 1D state

// Top-Down (Memoized Recursion)
long long f(int mask){
    if(mask == ((1 << n) - 1)) return 0; // base case: all bits set
    if(dp[mask] != -1 ) return dp[mask];

    long long ans = LLONG_MAX;
    for(int i = 0; i < n; i++){
        if(mask & (1 << i)) continue;
        
        // mask | i << i set the selected element as bit in mask
        ans = min(ans, cost(maks, i) + solve(mask | 1 << i));
    }

    // update dp
    return dp[mask] = ans;
}


// Bottom-Up (Iterative)
int full = (1 << n) - 1;
vector<long long> dp(1 << n, LLONG_MAX);

for(int mask = 0; mask < full; mask++){
    if(dp[mask] == LLONG_MAX) continue;

    for(int i = 0; i < n; i++){
        if(mask & (1 << i)) continue;
        int new_mask = mask | (1 << i);
        dp[new_mask] = min(dp[new_mask], dp[mask] + cost(mask, i));
    }
}

// dp[full] > answer

// unset bit
mask &= ~(1 << i);
  