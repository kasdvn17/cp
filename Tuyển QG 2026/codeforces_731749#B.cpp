#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
#define MOD 1000000007
using namespace std;

int n;
pair<int, int> dp[MAXX][2];
// stpltnn - so cach xoa
// dp[i][0]: ko giu dinh i
// dp[i][1]: giu dinh i
vector<int> path[MAXX];

void dfs(int x, int p) {
    dp[x][0] = {0, 1};
    dp[x][1] = {1, 1};
    for(auto v : path[x]) {
        if(v == p)
            continue;
        dfs(v, x);
        // dp[x][0]
        pair<int, int> mxx = max(dp[v][0], dp[v][1]);
        dp[x][0].first += mxx.first;
        if(dp[v][0].first == dp[v][1].first)
            dp[x][0].second = (dp[x][0].second * ((dp[v][0].second + dp[v][1].second) % MOD)) % MOD;
        else
            dp[x][0].second = (dp[x][0].second * mxx.second) % MOD;
        // dp[x][1]
        mxx = max(dp[v][0], {dp[v][1].first - 1, dp[v][1].second});
        dp[x][1].first += mxx.first;
        if(dp[v][0].first == dp[v][1].first - 1)
            dp[x][1].second = (dp[x][1].second * ((dp[v][0].second + dp[v][1].second) % MOD)) % MOD;
        else
            dp[x][1].second = (dp[x][1].second * mxx.second) % MOD;
    }
}

void print(pair<int, int> x) {
    // cout << x.first << " " << x.second << "\n";
}

void solve() {
    dfs(1, 0);
    print(dp[1][0]);
    print(dp[1][1]);
    if(dp[1][1].first == dp[1][0].first) {
        cout << dp[1][1].first << " " << ((dp[1][1].second + dp[1][0].second) % MOD);
    } else if(dp[1][1].first > dp[1][0].first) {
        cout << dp[1][1].first << " " << dp[1][1].second;
    } else {
        cout << dp[1][0].first << " " << dp[1][0].second;
    }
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
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}