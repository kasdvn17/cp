#include <bits/stdc++.h>
#define MAXX 100004
using namespace std;

struct E {
    int u, v, c, f;
};

int n, m, s, t, cnt = 2, tr[MAXX];
int summ = 0;
int c[MAXX];
int mxflow, ans = 1e9;
E edges[MAXX];
vector<int> res;
vector<int> path[MAXX];

int getDinh(int x, int chieu) {
    // 0 vao 1 ra
    return x + chieu * n;
}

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
    edges[cnt] = {v, u, 0, 0};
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

void solve() {
    s = 0, t = n + m + 1;
    for(int i = 1; i <= n; i++) {
        if(c[i] < 0) addedge(i, t, -c[i]);
        else addedge(s, i, c[i]);
        if(c[i] >= 0) summ += c[i];
    }
    while(findPath())
        incflow();
    cout << summ - mxflow << "\n";
    /* trace
    for(int i = 1; i <= n; i++)
        if(tr[i])
            cout << i << " ";
    */
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> c[i];
    cin >> m;
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        // addedge
        addedge(u, v, 1e9);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}