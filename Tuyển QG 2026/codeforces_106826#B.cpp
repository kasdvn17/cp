#include <bits/stdc++.h>
#define int long long
#define MOD 998244353
#define MAXX 200005
using namespace std;

int n, ans, deg[MAXX], dp[MAXX];
vector<int> path[MAXX];

int pow2(int x, int y) {
    if(y == 0)
        return 1;
    if(y == 1)
        return x % MOD;
    int t = pow2(x, y / 2);
    t = (t * t) % MOD;
    if(y & 1) return (t * x) % MOD;
    else return t;
}

void dfs(int x, int par) {
    if(deg[x] == 1 && x != 1) dp[x] = 1;
    for(auto v : path[x]) {
        if(v == par)
            continue;
        dfs(v, x);
        dp[x] += dp[v];
    }
}

void calc(int x, int par) {
    for(auto v : path[x]) {
        if(v == par)
            continue;
        int vv = dp[x];
        if(deg[x] == 1) vv++;
        if(deg[v] == 1) vv--;
        dp[v] = vv;
        calc(v, x);
    }
}

void solve() {
    ans = 0;
    for(int i = 1; i <= n; i++)
        dp[i] = 0;

    dfs(1, 0);
    calc(1, 0);
    for(int i = 1; i <= n; i++)
        if(deg[i] <= 2) ans = (ans + pow2(2, n - dp[i])) % MOD;
    cout << ans << "\n";

    for(int i = 1; i <= n; i++)
        path[i].clear(), deg[i] = 0;
}

void read() {
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        deg[u]++;
        deg[v]++;
        path[u].push_back(v);
        path[v].push_back(u);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while(t--) {
        read();
        solve();
    }
}