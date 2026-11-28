#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
#define tiii tuple<int, int, int>
using namespace std;

int n, m, d2[MAXX];
int d[MAXX][2];
vector<int> path[MAXX];
queue<int> q;
priority_queue<tiii, vector<tiii>, greater<tiii>> pq;
// dis - dinh - state

void solve() {
    memset(d2, -1, sizeof(d2));
    d2[2] = 0;
    q.push(2);
    while(q.size()) {
        int dinh = q.front();
        q.pop();
        for(auto v : path[dinh])
            if(d2[v] == -1)
                d2[v] = d2[dinh] + 1, q.push(v);
    }
    for(int i = 1; i <= n; i++)
        d[i][0] = d[i][1] = 1e18;
    d[1][0] = 0;
    d[1][1] = d2[1];
    pq.push({d[1][0], 1, 0});
    pq.push({d[1][1], 1, 1});
    while(pq.size()) {
        auto [kc, dinh, state] = pq.top();
        pq.pop();
        if(kc > d[dinh][state])
            continue;
        for(auto x : path[dinh]) {
            if(d[x][state] > kc + 1) {
                d[x][state] = kc + 1;
                pq.push({d[x][state], x, state});
            }
            if(state == 0 && d[x][1] > kc + 1 + d2[x]) {
                d[x][1] = kc + 1 + d2[x];
                pq.push({d[x][1], x, 1});
            }
        }
    }
    for(int i = 1; i <= n; i++)
        if(d[i][1] >= 1e18) {
            cout << -1;
            return;
        }
    for(int i = 3; i <= n; i++)
        cout << d[i][1] << " ";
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