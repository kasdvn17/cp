#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, L, R, C, st, en;
int mxc, d[MAXX];
int c[MAXX];
vector<pair<int, int>> path[MAXX];
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

void solve() {
    for(int i = 1; i <= n + mxc; i++)
        d[i] = 1e18;
    d[st] = 0;
    for(int i = 1; i <= n; i++) {
        if(i > 1) path[i].push_back({i - 1, L});
        if(i < n) path[i].push_back({i + 1, R});
    }
    pq.push({d[st], st});
    while(pq.size()) {
        auto [kc, dinh] = pq.top();
        pq.pop();
        if(kc > d[dinh])
            continue;
        for(auto [v, w] : path[dinh])
            if(kc + w < d[v]) {
                d[v] = kc + w;
                pq.push({d[v], v});
            }
    }
    cout << d[en];
}

void read() {
    cin >> n >> L >> R >> C >> st >> en;
    for(int i = 1; i <= n; i++) {
        cin >> c[i];
        mxc = max(mxc, c[i]);
        path[i].push_back({n + c[i], C});
        path[n + c[i]].push_back({i, 0});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}