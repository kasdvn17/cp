#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
#define MOD 1000000007
using namespace std;

int n, t, cel, h[MAXX], vis[MAXX];
int curcnt;
int fact[MAXX];
int sum[MAXX];
vector<int> path[MAXX];

int pow2(int x, int y) {
    if(y == 0) return 1;
    if(y == 1) return x;
    int T = pow2(x, y / 2);
    T = (T * T) % MOD;
    if(y & 1) return (T * x) % MOD;
    return T;
}

int inv(int x) {
    return pow2(x, MOD - 2);
}

int C(int n, int k) {
    if(n < k) return 0;
    return ((fact[n] * inv(fact[k])) % MOD) * inv(fact[n - k]) % MOD;
}

void dfs(int u, int p) {
    vis[u] = true;
    sum[u] = (h[u] <= cel);
    for(auto v : path[u])
        if(v != p) {
            dfs(v, u);
            sum[u] += sum[v];
        }
    if(h[u] > cel) sum[u] = 0;
}

void calc(int u, int p, int sumv) {
    int v1 = (C(sum[u], 2) * (sumv - sum[u])) % MOD;
    int v2 = (C(sumv - sum[u], 2) * sum[u]) % MOD;
    curcnt = (curcnt + v1 + v2) % MOD;
    for(auto v : path[u])
        if(v != p) {
            if(sum[u] == 0) calc(v, u, sum[v]);
            else calc(v, u, sumv);
        }
}

int calc() {
    // cout << "check: " << cel << "\n";
    curcnt = 0;
    for(int i = 1; i <= n; i++)
        sum[i] = vis[i] = 0;
    for(int i = 1; i <= n; i++)
        if(h[i] <= t && !vis[i]) {
            // cout << "dfs: " << i << "\n";
            dfs(i, -1);
            // for(int i = 1; i <= n; i++)
                // cout << sum[i] << " ";
            // cout << "\n";
            calc(i, -1, sum[i]);
        }
    return curcnt;
}

void solve() {
    fact[0] = 1;
    for(int i = 1; i <= n; i++)
        fact[i] = (fact[i - 1] * i) % MOD;
    cel = t;
    int tt = (2 * calc()) % MOD;
    cel = t - 1;
    int tt1 = (2 * calc()) % MOD;
    int z = (tt - tt1) % MOD;
    z = (z + MOD) % MOD;
    cout << z << "\n";
}

void read() {
    cin >> n >> t;
    for(int i = 1; i <= n; i++)
        cin >> h[i];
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