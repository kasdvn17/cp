#include <bits/stdc++.h>
#define MAXX 400005
using namespace std;

struct B {
    int u, v, w;
};

struct Q {
    int x, k;
};

int n, m, q, cntproc;
pair<int, int> par[MAXX];
int sz[MAXX];
Q queries[MAXX];
B canh[MAXX];
pair<int, int> processes[MAXX];
vector<int> vec;

int find_set(int x) {
    while(par[x].first != x)
        x = par[x].first;
    return x;
}

void join(int u, int v, int w) {
    u = find_set(u);
    v = find_set(v);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    par[u] = {v, w};
    sz[v] += sz[u];
}

bool cmp(B x, B y) {
    return x.w < y.w;
}

void solve() {
    sort(canh + 1, canh + m + 1, cmp);
    for(int i = 1; i <= n; i++)
        par[i] = {i, 0}, sz[i] = 1;
    for(int i = 1; i <= m; i++) {
        auto [u, v, w] = canh[i];
        join(u, v, w);
    }
    for(int i = 1; i <= q; i++) {
        auto [x, k] = queries[i];
        int cur = x, v = -1;
        while(sz[cur] < k) v = par[cur].second, cur = par[cur].first;
        cout << x << " " << cur << " " << sz[cur] << " " << v << "\n";
    }
}

void read() {
    cin >> n >> m >> q;
    for(int i = 1; i <= m; i++)
        cin >> canh[i].u >> canh[i].v >> canh[i].w;
    for(int i = 1; i <= q; i++)
        cin >> queries[i].x >> queries[i].k;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}