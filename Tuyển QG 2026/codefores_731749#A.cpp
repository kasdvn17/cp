#include <bits/stdc++.h>
#define int long long
#define MAXX 10002
using namespace std;

int n, res, has[MAXX], par[MAXX], h[MAXX], dp[MAXX][3];
// 0: add tai 1
// 1: ke voi con
// 2: ke voi cha
vector<int> path[MAXX];
vector<pair<int, int>> vec;

void dfs(int u, int p) {
    par[u] = p;
    h[u] = h[p] + 1;
    dp[u][0] = 1;
    dp[u][1] = 0;
    dp[u][2] = 0;
    bool found = false;
    int diff = 1e9;
    for(auto v : path[u]) {
        if(v == p)
            continue;
        dfs(v, u);
        dp[u][0] += min({dp[v][0], dp[v][1], dp[v][2]});
        dp[u][2] += min(dp[v][0], dp[v][1]);
        dp[u][1] += min({dp[v][0], dp[v][1]});
        diff = min(diff, max(0ll, dp[v][0] - dp[v][1]));
    }
    dp[u][1] += diff;
    // neu tat ca deu lay dp[v][1] thi can tim v sao cho dp[v][0] - dp[v][1] la nho nhat
}

void solve() {
    dfs(1, 0);
    cout << min(dp[1][0], dp[1][1]);
}

void read() {
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
}

signed main() {
    read();
    solve();
}