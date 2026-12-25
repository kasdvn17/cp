#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, a, b;
int c[MAXX], h[MAXX], bit[MAXX];
// chi co max 2 lan chup thoi

void update(int idx, int val) {
    while(idx <= 5) {
        bit[idx] += val;
        idx += idx & (-idx);
    }
}

int query(int idx) {
    int res = 0;
    while(idx > 0) {
        res += bit[idx];
        idx -= idx & (-idx);
    }
    return res;
}

void solve() {
    sort(bit + 1, bit + n + 1);
    int mid = bit[n / 2];
    memset(bit, 0, sizeof(bit));
    int res = 2 * b, cur = 0;
    for(int i = 1; i <= n; i++)
        c[i] = h[i] <= mid ? 1 : 2;
    for(int i = 1; i <= n; i++) {
        cur += query(5) - query(c[i]);
        update(c[i], 1);
    }
    res = min(res, b + cur * a);
    cur = 0;
    memset(bit, 0, sizeof(bit));
    for(int i = 1; i <= n; i++)
        c[i] = h[i] <= mid ? 2 : 1;
    for(int i = 1; i <= n; i++) {
        cur += query(5) - query(c[i]);
        update(c[i], 1);
    }
    res = min(res, b + cur * a);
    cout << res;
}

void read() {
    cin >> n >> a >> b;
    for(int i = 1; i <= n; i++)
        cin >> h[i], bit[i] = h[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}