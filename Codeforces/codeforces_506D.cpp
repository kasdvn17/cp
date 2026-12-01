#include <bits/stdc++.h>
#define MAXX 100005
#define MBSIZE 320
using namespace std;

struct E {
    int u, v, c;
};

int n, m, q, BSIZE = 320, ans[MAXX];
int par[MAXX], sz[MAXX], dupp[MAXX];
int rev[MBSIZE][MAXX];
E edges[MAXX];
pair<int, int> queries[MAXX];
vector<int> hev, children[MAXX];
vector<pair<int, int>> all;
set<pair<int, int>> has;
map<pair<int, int>, int> okk;

int find_set(int u) {
    if(u == par[u])
        return u;
    return par[u] = find_set(par[u]);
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

bool cmp(E x, E y) {
    return x.c < y.c;
}

void solve() {
    sort(edges + 1, edges + m + 1, cmp);
    int l = 1;
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1;
    while(l <= m) {
        int r = l;
        while(r <= m && edges[r].c == edges[l].c)
            r++;
        r--;
        int c = edges[l].c;
        vector<int> vec;
        for(int j = l; j <= r; j++) {
            auto [u, v, _] = edges[j];
            join(u, v);
            vec.push_back(u);
            vec.push_back(v);
        }
        sort(vec.begin(), vec.end());
        vec.erase(unique(vec.begin(), vec.end()), vec.end());
        if(r - l + 1 <= BSIZE) {
            for(auto u : vec)
                children[find_set(u)].push_back(u);
            for(auto u : vec) {
                if(u != par[u])
                    continue;
                for(int i = 1; i < children[u].size(); i++)
                    for(int j = 0; j < i; j++) {
                        pair<int, int> tar = {min(children[u][i], children[u][j]), max(children[u][i], children[u][j])};
                        if(okk.find(tar) == okk.end())
                            continue;
                        ans[okk[tar]]++;
                    }
                children[u].clear();
            }
        } else {
            for(auto u : vec)
                rev[c][u] = find_set(u);
            hev.push_back(c);
        }
        // reset
        for(auto u : vec)
            par[u] = u, sz[u] = 1;
        l = r + 1;
    }
    for(int i = 1; i <= q; i++) {
        if(dupp[i]) {
            cout << ans[dupp[i]] << "\n";
            continue;
        }
        auto [u, v] = queries[i];
        for(auto xx : hev)
            if(rev[xx][u] != 0 && rev[xx][u] == rev[xx][v])
                ans[i]++;
        cout << ans[i] << "\n";
    }
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].c;
    cin >> q;
    for(int i = 1; i <= q; i++) {
        cin >> queries[i].first >> queries[i].second;
        if(queries[i].first > queries[i].second) swap(queries[i].first, queries[i].second);
        pair<int, int> v = {queries[i].first, queries[i].second};
        if(okk.find(v) != okk.end())
            dupp[i] = okk[v];
        else
            okk[v] = i;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}