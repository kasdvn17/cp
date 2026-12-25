#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
#define INF 1000000000

using namespace std;

int n;
int dp[MAXX][4];
vector<int> path[MAXX];

// dp[u][0]: u ko co xu, da an toan
// dp[u][1]: u ko co xu, chua an toan => can 1 cha co xu
// dp[u][2]: u co xu, ko phai la => luon an toan
// dp[u][3]: u co xu, la la => can 1 cha hoac ong co xu

// dp[u][0] = tong cac min(dp[v][0], dp[v][2]) va luu dp[v][2] - min(dp[u][2], dp[u][0]) lay 2 thang nho nhat
// dp[u][1] = tong cac min(dp[v][0], dp[v][2], dp[v][3])
// dp[u][2] = tong min(dp[v][0,1,2,3]) + 1
// dp[u][3] = 1 khi la la hoac INF khi ko la gi

void dfs(int x, int p) {
    dp[x][2] = 1;
    dp[x][3] = INF;
    int cnt = 0;
    pair<int, int> best = {INF, INF};
    int best2 = INF;
    for(auto v : path[x]) {
        if(v == p)
            continue;
        cnt++;
        dfs(v, x);
        dp[x][0] += min(dp[v][0], dp[v][2]);
        int z = dp[v][2] - min(dp[v][2], dp[v][0]);
        if(best.first > z) best = {z, best.first};
        else if(best.second > z) best = {best.first, z};
        best2 = min(best2, min(dp[v][2], dp[v][3]) - min({dp[v][0], dp[v][2], dp[v][3]}));
        dp[x][1] = dp[x][1] + min({dp[v][0], dp[v][2], dp[v][3]});
        dp[x][2] = dp[x][2] + min({dp[v][0], dp[v][1], dp[v][2], dp[v][3]});
    }
    dp[x][0] += best.first + best.second;
    dp[x][1] += best2;
    if(!cnt)
        dp[x][0] = dp[x][1] = dp[x][2] = INF, dp[x][3] = 1;
}

void solve() {
    dfs(1, 0);
    cout << min({dp[1][0], dp[1][2], dp[1][3]});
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