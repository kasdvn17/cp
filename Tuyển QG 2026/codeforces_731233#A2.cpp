#include <bits/stdc++.h>
#define MAXX 100004
using namespace std;

struct E {
    int u, v, c, f;
};

int n, m, s, t, cnt = 2, ori, tr[MAXX];
int mxflow, ans = 1e9;
E edges[MAXX];
vector<int> path[MAXX];

bool findPath() {
    memset(tr, 0, sizeof(tr));
    tr[s] = -1;
    queue<int> q;
    q.push(s);
    while(q.size()) {
        int u = q.front();
        q.pop();
        for(auto idx : path[u]) {
            int v = edges[idx].v;
            if(!tr[v] && edges[idx].c > edges[idx].f) {
                tr[v] = idx;
                q.push(v);
                if(v == t) return true;
            }
        }
    }
    return false;
}

void addedge(int u, int v, int c) {
    edges[cnt] = {u, v, c, 0};
    path[u].push_back(cnt++);
    edges[cnt] = {v, u, c, 0};
    path[v].push_back(cnt++);
}

void incflow() {
    int delta = 1e9;
    int v = t;
    while(v != s) {
        int idx = tr[v];
        delta = min(delta, edges[idx].c - edges[idx].f);
        v = edges[idx].u;
    }
    v = t;
    while(v != s) {
        int idx = tr[v];
        edges[idx].f += delta;
        edges[idx ^ 1].f -= delta;
        v = edges[idx].u;
    }
    mxflow += delta;
}

void reset() {
    for(int i = 1; i <= cnt; i++)
        edges[i].f = 0;
    mxflow = 0;
}

void solve() {
    for(int i = 2; i <= n; i++) {
        s = 1, t = i;
        reset();
        while(mxflow < ans && findPath())
            incflow();
        ans = min(ans, mxflow);
    }
    cout << ans;
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        addedge(u, v, 1);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}