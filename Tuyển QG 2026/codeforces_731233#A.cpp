#include <bits/stdc++.h>
#define MAXX 200002
#define MX 1000000007
using namespace std;

struct E {
    int u, v, c, f;
};

int n, m, s, t, cnt, tr[MAXX];
int mxflow;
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

void incflow() {
    int delta = MX;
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

void solve() {
    while(findPath())
        incflow();
    cout << mxflow;
}

void read() {
    cin >> n >> m >> s >> t;
    cnt = 2;
    for(int i = 1; i <= m; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        edges[cnt] = {u, v, c, 0};
        path[u].push_back(cnt++);
        edges[cnt] = {v, u, 0, 0};
        path[v].push_back(cnt++);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}