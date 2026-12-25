#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct Edge {
    int u, v, w;
};

int n, m;
int s[MAXX], b[MAXX], vis[MAXX];
long double a[MAXX];
Edge edges[MAXX];
vector<pair<int, int>> path[MAXX];
// a[i] = s[i] * t + b[i]

void solve() {
    for(int i = 1; i <= n; i++) {
        if(vis[i])
            continue;
        vis[i] = true;
        s[i] = 1;
        b[i] = 0;
        // a[i] = t
        pair<bool, int> ft = {false, -1}; // da co dinh - cur t hien tai
        queue<int> q;
        vector<int> tot;
        q.push(i);
        while(q.size()) {
            int u = q.front();
            tot.push_back(u);
            q.pop();
            for(auto [v, w] : path[u]) {
                if(!vis[v]) {
                    // a[u] + a[v] = w
                    // a[v] = w - a[u]
                    // a[v] = w - s[u] * t - b[u]
                    // a[v] = -s[u] * t + w - b[u]
                    s[v] = -s[u];
                    b[v] = w - b[u];
                    vis[v] = true;
                    q.push(v);
                } else {
                    // a[u] + a[v] = w
                    // (s[u] + s[v]) * t + b[u] + b[v] - w = 0
                    // (s[u] + s[v]) * t = w - b[u] - b[v]
                    int rig = w - b[u] - b[v];
                    int lft = s[u] + s[v];
                    if(lft == 0 && rig != 0) {
                        cout << "invalid";
                        return;
                    }
                    if(lft == 0 && rig == 0)
                        continue;
                    // vi lft != 0 => s[u] = s[v] = 2 * s[u]
                    int double2t = rig / s[u]; // double2t = 2 * t :)))
                    if(ft.first && ft.second != double2t) {
                        cout << "invalid";
                        return;
                    }
                    ft = {true, double2t};
                }
            }
        }
        if(!ft.first) {
            // minimize sig(|a[i]|)
            // = sig(|s[i] * t + b[i]|)
            // neu s[i] = -1 => |-t + b[i]| = |t - b[i]|
            // neu s[i] = 1 => |t + b[i]|
            vector<int> meds;
            for(auto x : tot)
                if(s[x] == -1) meds.push_back(b[x]);
                else meds.push_back(-b[x]);
            sort(meds.begin(), meds.end());
            int idx = meds.size() / 2;
            ft = {true, 2 * meds[idx]};
        }
        for(auto x : tot) {
            // a[i] = s[i] * t + b[i]
            // 2 * a[i] = s[i] * double2t + 2 * b[i]
            long double rig = s[x] * ft.second + 2 * b[x];
            a[x] = rig / 2.0;
        }
    }
    cout << fixed << setprecision(6);
    for(int i = 1; i <= n; i++)
        cout << a[i] << " ";
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        path[u].push_back({v, w});
        path[v].push_back({u, w});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}