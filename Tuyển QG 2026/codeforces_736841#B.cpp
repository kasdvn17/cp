//author: twinkle
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define int long long
#define endl "\n"
#define fi first 
#define se second
#define pll pair<ll,ll>
#define mod 1000000007
#define inf 1000000000000000000LL
#define pii pair<int,int>
#define all(a) a.begin(), a.end()
#define pb push_back
#define task "kpaths"
#define tuti cin.tie(0)->sync_with_stdio(0); ios_base::sync_with_stdio(false)
const int mn = 3e5 + 5;

int n, k, A[1005], sz[1005];
vector<int>adj[mn];

int dp[1005][1005][2], f[1005][3];

void dfs(int u, int parent) {
    sz[u] = 1;
    for (int v : adj[u]) {
        if (v != parent) {
            dfs(v, u);
            sz[u] += sz[v];
        }
    }

    for (int i = 0; i <= k + 1; i++) f[i][0] = f[i][1] = f[i][2] = -1e18;
    f[0][0] = 0;
    int _A = 1;

    for (int v : adj[u]) {
        if (v == parent) continue;

        for (int cur = _A; cur >= 0; cur--) {
            for (int add = sz[v]; add >= 0; add--) {
                if (cur + add - 1 > k) continue;
                for (int t = 0; t < 3; t++) f[cur + add][t] = max(f[cur + add][t], f[cur][t] + max(dp[v][add][0], dp[v][add][1]));

                f[cur + add][1] = max(f[cur + add][1], f[cur][0] + dp[v][add][1] + A[u]);
                if (cur > 0 && add > 0) f[cur + add - 1][2] = max(f[cur + add - 1][2], f[cur][1] + dp[v][add][1]);
            }
        }
        _A += sz[v];
    }

    for (int cur = 0; cur <= k; cur++) {
        dp[u][cur][0] = max(f[cur][0], f[cur][2]);
        dp[u][cur][1] = f[cur][1];

        if (cur >= 1) dp[u][cur][1] = max(dp[u][cur][1], f[cur - 1][0] + A[u]);
    }
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> A[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= k + 1; j++) dp[i][j][0] = dp[i][j][1] = -1e18;
    }
    dfs(1, 0);
    cout << max(dp[1][k][0], dp[1][k][1]);
}

signed main() {
    if (fopen(task".INP", "r")) {
        freopen(task".INP", "r", stdin);
        freopen(task".OUT", "w", stdout);
    }
    tuti;
    int T = 1;
    // cin >> T;
    while (T--) solve();
}