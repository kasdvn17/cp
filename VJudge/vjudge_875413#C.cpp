#include <bits/stdc++.h>
#define MAXX 1000002
using namespace std;

struct Q {
    int l, k, idx;
};

int n, q, N, a[MAXX], ans[MAXX], seen[MAXX];
set<pair<int, int>> tansuat;
int seg[4 * MAXX];
vector<int> path[MAXX];
vector<Q> queries[MAXX];

void update(int pos, int val) {
    for (int p = pos - 1 + N; p > 0; p >>= 1) {
        seg[p] += val;
    }
}

int query(int r) {
    int res = 0;
    for (int l = N, R = r + N; l < R; l >>= 1, R >>= 1) {
        if (l & 1) res += seg[l++];
        if (R & 1) res += seg[--R];
    }
    return res;
}

int walk(int l, int k) {
    int target = (l > 1 ? query(l - 1) : 0) + k;
    if (seg[1] < target) return -1;

    int idx = 1;
    while (idx < N) {
        if (seg[idx << 1] >= target) {
            idx = idx << 1;
        } else {
            target -= seg[idx << 1];
            idx = (idx << 1) | 1;
        }
    }
    return idx - N + 1;
}

void dfs(int u, int p) {
    seen[a[u]]++;
    if (seen[a[u]] > 1) {
        int v = seen[a[u]] - 1;
        tansuat.erase({v, a[u]});
        update(v, -1);
    }
    tansuat.insert({seen[a[u]], a[u]});
    update(seen[a[u]], 1);
    for (auto [l, k, idx] : queries[u]) {
        int f = walk(l, k);
        if (f == -1) ans[idx] = -1;
        else ans[idx] = tansuat.lower_bound({f, 0})->second;
    }
    for (auto v : path[u]) {
        if (v == p) continue;
        dfs(v, u);
    }
    tansuat.erase({seen[a[u]], a[u]});
    update(seen[a[u]], -1);
    seen[a[u]]--;
    if (seen[a[u]] > 0) {
        tansuat.insert({seen[a[u]], a[u]});
        update(seen[a[u]], 1);
    }
}

void solve() {
    int tmp = __lg(n) + 1;
    N = 1 << tmp;
    dfs(1, 0);
    for (int i = 1; i <= q; i++)
        cout << ans[i] << " ";
    cout << "\n";
}

void read() {
    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        path[i].clear();
        queries[i].clear();
    }
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        path[p].push_back(i);
        path[i].push_back(p);
    }
    for (int i = 1; i <= q; i++) {
        int v, l, k;
        cin >> v >> l >> k;
        queries[v].push_back({l, k, i});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while (t--) {
        read();
        solve();
    }
}