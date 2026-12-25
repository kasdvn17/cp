#include <bits/stdc++.h>
#define int long long
#define MAXX 10002
#define MXBIT 10
#define MXMASK 1024
#define MOD 998244353
using namespace std;

int n, m, res = 0, a[MAXX], x[MAXX];
int dp[MAXX];
vector<int> path[MAXX];

void dfs(int u, int p) {
    for(auto v : path[u]) {
        if(v == p)
            continue;
        dfs(v, u);
        dp[u] = (dp[u] * (dp[v] + 1)) % MOD;
    }
}

void solve() {
    for(int s = 1; s < (1 << m); s++) {
        int tot = 0;
        for(int i = 1; i <= n; i++)
            dp[i] = s >> a[i] & 1;
        dfs(1, 0);
        for(int i = 1; i <= n; i++)
            tot = (tot + dp[i]) % MOD;
        if((m - __builtin_popcount(s)) % 2) res = (res - tot + MOD) % MOD;
        else res = (res + tot) % MOD;
    }
    // res = (res + M;
    cout << res;
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> a[i], a[i]--;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
}

void file() {
    if(fopen("fullstree.inp", "r")) {
        freopen("fullstree.inp", "r", stdin);
        freopen("fullstree.out", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}