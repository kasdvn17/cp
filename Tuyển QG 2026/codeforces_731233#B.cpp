#include <bits/stdc++.h>
#define MAXX 100004
using namespace std;

struct E {
    int u, v, c, f;
};

int n, m, s, t, cnt, ori, tr[MAXX];
vector<int> res[MAXX], jobs[MAXX];
int mxflow, mxxviec;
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
    edges[cnt] = {v, u, 0, 0};
    path[v].push_back(cnt++);
}

void incflow() {
    int delta = mxxviec;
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
    for(int i = 0; i <= n + m + 1; i++)
        path[i].clear();
}

bool check(int mx) {
    mxxviec = mx;
    mxflow = 0;
    s = 0, t = n + m + 1;
    cnt = 2;
    reset();
    for(int i = 1; i <= n; i++)
        addedge(s, i, mx);
    for(int i = n + 1; i <= n + m; i++)
        addedge(i, t, 1);
    for(int i = 1; i <= n; i++)
        for(auto x : jobs[i])
            addedge(i, x, 1);
    while(findPath())
        incflow();
    if(mxflow < m)
        return false;
    return true;
}

void solve() {
    ori = cnt;
    int l = 1, r = m, ans = m + 1;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(check(mid))
            ans = mid, r = mid - 1;
        else
            l = mid + 1;
    }
    if(ans == m + 1) {
        cout << "NO";
        return;
    }
    check(ans);
    cout << "YES\n" << ans << "\n";
    for(int i = 2; i <= cnt; i++)
        if(edges[i].v > n && edges[i].v <= n + m && edges[i].f == 1)
            res[edges[i].u].push_back(edges[i].v - n);
    for(int i = 1; i <= n; i++) {
        for(auto x : res[i])
            cout << x << " ";
        cout << "0\n";
    }
}

void read() {
    cin >> m >> n;
    for(int i = 1; i <= n; i++) {
        int work;
        while(cin >> work) {
            if(work == 0)
                break;
            jobs[i].push_back(work + n);
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}