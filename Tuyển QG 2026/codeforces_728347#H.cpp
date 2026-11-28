#include <bits/stdc++.h>
#define ll long long
#define MAXX 500005
using namespace std;

int n, m, blk[MAXX];
ll res;
vector<int> path[MAXX];
int parb[MAXX], szb[MAXX];
int parw[MAXX], szw[MAXX];
set<int> rmn;
queue<int> q;
vector<pair<int, int>> vec;

int find_set(int u, int par[MAXX]) {
    if(u == par[u])
        return u;
    return par[u] = find_set(par[u], par);
}

void join(int u, int v, int par[MAXX], int sz[MAXX]) {
    u = find_set(u, par);
    v = find_set(v, par);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    par[u] = v;
    sz[v] += sz[u];
}

void solve() {
    for(int i = 1; i <= n; i++) {
        parb[i] = i, szb[i] = 1;
        parw[i] = i, szw[i] = 1;
        rmn.insert(i);
    }
    for(int i = 1; i <= n; i++)
        for(auto x : path[i])
            join(i, x, parb, szb);
    while(rmn.size()) {
        int st = *rmn.begin();
        rmn.erase(rmn.begin());
        q.push(st);
        while(q.size()) {
            int u = q.front();
            q.pop();
            for(auto x : path[u]) blk[x] = u;
            for(auto it = rmn.begin(); it != rmn.end(); ) {
                int v = *it;
                if(blk[v] != u) {
                    q.push(v);
                    join(st, v, parw, szw);
                    it = rmn.erase(it);
                } else it++;
            }
        }
    }
    for(int i = 1; i <= n; i++)
        vec.push_back({find_set(i, parb), find_set(i, parw)});
    sort(vec.begin(), vec.end());
    int cur = 1;
    for(int i = 1; i < n; i++) {
        if(vec[i] == vec[i - 1])
            cur++;
        else {
            res += 1ll * cur * (cur - 1) / 2;
            cur = 1;
        }
    }
    res += 1ll * cur * (cur - 1) / 2;
    cout << res;
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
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