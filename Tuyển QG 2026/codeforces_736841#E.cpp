#include <bits/stdc++.h>
#define int long long
#define MOD 1000000007
#define MAXX 200005
using namespace std;

struct E {
    int u, v, c;
};

int n, res, vis[MAXX], par[MAXX], sz[MAXX], S[MAXX];
int col[MAXX];
int l[MAXX], r[MAXX], x[MAXX];
vector<pair<int, int>> path[MAXX];
vector<E> edges;

int find_set(int u) {
    if(u == par[u])
        return u;
    return par[u] = find_set(par[u]);
}

int pow2(int x, int y) {
    if(y == 0)
        return 1;
    if(y == 1)
        return x;
    int T = pow2(x, y / 2);
    T = (T * T) % MOD;
    if(y & 1)
        return (T * x) % MOD;
    return T;
}

void join(int u, int v) {
    u = find_set(u);
    v = find_set(v);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    par[u] = v;
    sz[v] += sz[u];
}

void addedge(int u, int v, int c) {
    path[u].push_back({v, c});
    path[v].push_back({u, c});
    edges.push_back({u, v, c});
}

void solve(int Sn) {
    int tplt = 0;
    edges.clear();
    for(int i = 0; i <= n; i++)
        par[i] = i, sz[i] = 1, vis[i] = false, S[i] = -1, path[i].clear();
    S[0] = 0, S[n] = Sn;
    for(int i = 1; i <= n; i++) {
        int lft = i - l[i], rig = i + r[i];
        if(i <= l[i]) {
            int rmn = l[i] - i;
            lft = n - rmn;
        }
        if(i + r[i] > n) {
            int rmn = i + r[i] - n;
            rig = rmn;
        }
        if(lft <= rig) {
            // S[rig] xor S[lft - 1] == 0 => S[rig] = S[lft - 1]
            // else S[rig] != S[lft - 1]
            addedge(lft - 1, rig, x[i]);
        } else {
            // S[rig - 1] xor S[lft] = x[i] ^ S[n]
            int vv = x[i] ^ S[n];
            addedge(lft - 1, rig, vv);
        }
    }
    if(S[n]) addedge(0, n, 1); // 1 la khac
    else addedge(0, n, 0); // 0 la bang
    for(int i = 0; i <= n; i++) {
        if(vis[i])
            continue;
        queue<int> q;
        S[i] = 0;
        vis[i] = true;
        q.push(i);
        while(q.size()) {
            int z = q.front();
            q.pop();
            int rev = 1 - S[z];
            for(auto [v, c] : path[z]) {
                int col = c == 1 ? rev : S[z];
                join(z, v);
                if(S[v] != -1 && S[v] != col)
                    return;
                if(vis[v])
                    continue;
                vis[v] = true;
                S[v] = col;
                q.push(v);
            }
        }
    }
    for(int i = 0; i <= n; i++)
        if(par[i] == i) tplt++;
    res = (res + pow2(2, tplt - 1)) % MOD;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> l[i] >> r[i] >> x[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve(0);
    solve(1);
    cout << res;
}