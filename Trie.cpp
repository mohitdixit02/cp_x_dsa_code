class Node{
    private:
        char val;
        vector<Node*> childern;
        vector<int> v;
    public:
        Node(char x){
            val = x;
            childern.assign(11, NULL);
        }
        char getVal(){
            return val;
        }
        Node* addChild(char x){
            Node* node = new Node(x);
            int ind = (x - 'a');
            childern[ind] = node;
            return node;
        }
        Node* getChild(char x){
            int ind = (x - 'a');
            return childern[ind];
        }
        vector<Node*> getChildernList() {
            return childern;
        }
        void setInitialPosition(int p){
            v.emplace_back(p);
        }
        vector<int> getPosition() {
            return v;
        }
        void setPosition(vector<int> x){
            sort(x.begin(), x.end());
            v = x;
        }
        void printChild(){
            for(auto i : childern){
                if(i != NULL){
                    cout << (i -> getVal()) << " ";
                }
            }
            cout << endl;
        }
};

int solve(int &n, int mask, long long inv[10][10], vector<int> &dp){
    if(mask == (1 << n) - 1) return 0;
    if(dp[mask] != -1) return dp[mask];
    int ans = INT_MAX;
    for(int i = 0; i < n; i++){
        if(!(mask & (1 << i))){
            int cost = 0;
            for(int k = 0; k < n; k++){
                if(mask & (1 << k)) cost += inv[k][i];
            }
            int soln = solve(n, mask | (1 << i), inv, dp);
            if(soln != INT_MAX) soln += cost;
            ans = min(ans, soln);
        }
    }
    return dp[mask] = ans;
}

pair<int, vector<int>> getInvCount(vector<vector<int>> &g){
    int n = g.size();
    long long inv[10][10]={};

    for(int u = 0; u < n; u++){
        for(int v = u + 1; v < n; v++){
            int un = g[u].size();
            int vn = g[v].size();
            int invc = 0;
            if(un > vn){
                for(int k = 0; k < vn; k++){
                    invc += g[u].end() - upper_bound(g[u].begin(), g[u].end(), g[v][k]);
                }
            }
            else{
                for(int k = 0; k < un; k++){
                    invc += lower_bound(g[v].begin(), g[v].end(), g[u][k]) - g[v].begin();
                }
            }
            inv[u][v] = invc;
            inv[v][u] = 1ll*(un*vn) - invc;
        }
    }
    
    vector<int> dp(1<<n, -1);
    int ans = solve(n, 0, inv, dp);
    if(ans == INT_MAX) ans = 0;

    vector<int> v;
    for(auto i : g){
        for(auto j : i) v.emplace_back(j);
    }
    return {ans, v};
}

int f(Node* node){
    if(node == NULL) return 0;
    int count = 0;
    vector<vector<int>> g;
    for(auto i : node -> getChildernList()){
        if(i != NULL){
            count += f(i);
            vector<int> child_pos = (i -> getPosition());
            if(child_pos.size() > 0) g.emplace_back(child_pos);
        }
    }

    auto [c, pos] = getInvCount(g);
    vector<int> cpos = node -> getPosition();
    if(cpos.size() > 0){
        for(auto x : pos){
            if(cpos[0] > x) c++;
        }
        pos.emplace_back(cpos[0]);
    }

    node -> setPosition(pos);

    return c + count;
}

class Solution {
public:
    int minInversions(vector<string>& words, vector<int>& target) {
        unordered_map <int,int> m;
        for(int i = 0; i < target.size(); i++){
            m[target[i]] = i;
        }

        Node* root = new Node('-');
        int n = words.size();

        for(int i = 0; i < n; i++){
            string word = words[i];
            int ws = word.size();
            int p = 0;
            Node* node = root;
            while(p < ws){
                char tc = word[p];
                Node* child = node -> getChild(tc);
                if(child == NULL){
                    node = node -> addChild(tc);
                }
                else node = child;
                if(p == ws - 1){
                    node -> setInitialPosition(m[i]);
                }
                p++;
            }
        }

        return f(root);
    }
};