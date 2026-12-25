#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, res, dp[MAXX], cnt[MAXX];
vector<int> path[MAXX];

void dfs(int x, int p, int st) {
    int sum = 0;
    bool cur = st || cnt[x];
    for(auto v : path[x]) {
        if(v == p)
            continue;
        dfs(v, x, cur);
        sum += dp[v];
    }
    if(cnt[x] == 1) {
        dp[x] = max(sum - 1, 1);
    } else dp[x] = sum;
    res = max(res, dp[x] + st);
}

void solve() {
    dfs(1, 0, 0);
    cout << res;
}

void read() {
    string str;
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
    cin >> str;
    for(int i = 1; i <= n; i++)
        cnt[i] = str[i - 1] - '0';
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}