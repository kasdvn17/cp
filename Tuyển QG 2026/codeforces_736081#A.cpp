#include <bits/stdc++.h>
#define ll long long
#define MAXX 1000005
using namespace std;

int n, q;
int timdfs, euler[MAXX], tin[MAXX], tout[MAXX];
int h[MAXX];
ll ans[MAXX], bit[MAXX];
vector<pair<int, int>> queries[MAXX];
vector<int> path[MAXX];

void dfs(int x, int p) {
    tin[x] = ++timdfs;
    euler[timdfs] = x;
    h[x] = h[p] + 1;
    for(auto v : path[x])
        if(v != p)
            dfs(v, x);
    tout[x] = timdfs;
}

void update(int idx, int val) {
    while(idx <= n) {
        bit[idx] += val;
        idx += idx & (-idx);
    }
}

ll query(int idx) {
    ll res = 0;
    while(idx > 0) {
        res += bit[idx];
        idx -= idx & (-idx);
    }
    return res;
}

void solve() {
    dfs(1, 0);
    stack<int> st;
    for(int i = 1; i <= n; i++) {
        int z = euler[i];
        for(auto [k, x] : queries[z]) {
            update(h[z], x);
            if(h[z] + k + 1 <= n)
                update(h[z] + k + 1, -x);
        }
        ans[z] = query(h[z]);
        st.push(z);
        while(st.size() && tout[st.top()] == i) {
            int zz = st.top();
            st.pop();
            for(auto [k, x] : queries[zz]) {
                update(h[zz], -x);
                if(h[zz] + k + 1 <= n)
                    update(h[zz] + k + 1, x);
            }
        }
    }
    for(int i = 1; i <= n; i++)
        cout << ans[i] << "\n";
}

void read() {
    cin >> n >> q;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
    for(int i = 1; i <= q; i++) {
        int u, k, x;
        cin >> u >> k >> x;
        queries[u].push_back({k, x});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}