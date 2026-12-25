#include <bits/stdc++.h>
#define MAXX 3000002
using namespace std;

struct Comp {
    bool operator()(pair<int, int> x, pair<int, int> y) const {
        if(x.first != y.first) return x.first > y.first;
        return x.second < y.second;
    }
};

int n, h[MAXX], sz[MAXX], cnt[MAXX], res[MAXX];
int euler[MAXX], tin[MAXX], tout[MAXX], timdfs;
set<pair<int, int>, Comp> setans;
pair<int, int> curmax = {0, 0};
// max cnt - min height
vector<int> path[MAXX];

void dfs(int x, int p) {
    sz[x] = 1;
    tin[x] = ++timdfs;
    euler[timdfs] = x;
    for(auto v : path[x])
        if(v != p)
            h[v] = h[x] + 1, dfs(v, x), sz[x] += sz[v];
    tout[x] = ++timdfs;
}

void add(int x) {
    if(x == 0)
        return;
    int height = h[x];
    cnt[height]++;
    if(cnt[height] != 1)
        setans.erase({cnt[height] - 1, height});
    setans.insert({cnt[height], height});
}

void del(int x) {
    if(x == 0)
        return;
    int height = h[x];
    cnt[height]--;
    setans.erase({cnt[height] + 1, height});
    if(cnt[height] > 0)
        setans.insert({cnt[height], height});
}

int ans(int height) {
    if(!setans.size())
        return 0;
    int vv = setans.begin()->second;
    return vv - height;
}

void sack(int x, int p, int keep) {
    int mx = -1, big = -1;
    for(auto v : path[x])
        if(v != p && sz[v] > mx)
            mx = sz[v], big = v;
    for(auto v : path[x])
        if(v != p && v != big)
            sack(v, x, 0);
    if(big != -1)
        sack(big, x, 1);
    for(auto v : path[x])
        if(v != p && v != big)
            for(int zz = tin[v]; zz < tout[v]; zz++)
                add(euler[zz]);
    add(x);
    res[x] = ans(h[x]);
    if(!keep)
        for(int zz = tin[x]; zz < tout[x]; zz++)
            del(euler[zz]);
}

void solve() {
    dfs(1, 0);
    sack(1, 0, 1);
    for(int i = 1; i <= n; i++)
        cout << res[i] << "\n";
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