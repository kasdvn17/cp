#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, m, a, b;
int bac[MAXX], has[MAXX];
vector<int> path[MAXX];

bool check(int x, int tocheck) {
    if(has[x] != -1 && has[x] <= tocheck)
        return true;
    return false;
}

void solve() {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; // so luong hien tai
    bac[b] = 1;
    pq.push({bac[b], b});
    while(pq.size()) {
        auto [kc, dinh] = pq.top();
        pq.pop();
        if(kc > bac[dinh])
            continue;
        int nxt = bac[dinh] + 1;
        for(auto v : path[dinh]) {
            if(bac[v] && bac[v] <= nxt)
                continue;
            if(check(v, nxt)) {
                bac[v] = nxt;
                pq.push({bac[v], v});
            } else {
                has[v] = nxt;
            }
        }
    }
    // for(int i = 1; i <= n; i++)
    //     cout << bac[i] << " ";
    // cout << " CHECK\n";
    cout << bac[a] - 1 << "\n";
}

void read() {
    cin >> n >> m >> a >> b;
    
    for(int i = 1; i <= n; i++)
        has[i] = -1, bac[i] = 0, path[i].clear();
    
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

    int t;
    cin >> t;
    while(t--) {
        read();
        solve();
    }
}