#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

int n, a[MAXX], rev[MAXX], q[MAXX], res[MAXX];
int del[MAXX], death[MAXX];
int bit[MAXX];
vector<pair<int, int>> lef, rig;

void update(int idx, int val) {
    while(idx <= n) {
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

void dnc(int l, int r) {
    if(l >= r) return;
    int mid = (l + r) >> 1;
    dnc(l, mid);
    dnc(mid + 1, r);
    lef.clear();
    rig.clear();
    for(int i = l; i <= mid; i++)
        lef.push_back({a[i], death[i]});
    for(int i = mid + 1; i <= r; i++)
        rig.push_back({a[i], i});
    sort(lef.begin(), lef.end(), greater<pair<int, int>>());
    sort(rig.begin(), rig.end(), greater<pair<int, int>>());
    int ptr = 0, cnt = 0;
    for(auto [val, idx] : rig) {
        while(ptr < lef.size() && lef[ptr].first > val) {
            update(lef[ptr].second, 1);
            cnt++;
            ptr++;
        }
        del[idx] += cnt - query(death[idx]);
    }
    for(int i = 0; i < ptr; i++)
        update(lef[i].second, -1);
    lef.clear();
    rig.clear();
    for(int i = l; i <= mid; i++)
        lef.push_back({a[i], i});
    for(int i = mid + 1; i <= r; i++)
        rig.push_back({a[i], death[i]});
    sort(lef.begin(), lef.end());
    sort(rig.begin(), rig.end());
    ptr = 0, cnt = 0;
    for(auto [val, idx] : lef) {
        while(ptr < rig.size() && rig[ptr].first < val) {
            update(rig[ptr].second, 1);
            cnt++;
            ptr++;
        }
        del[idx] += cnt - query(death[idx]);
    }
    for(int i = 0; i < ptr; i++)
        update(rig[i].second, -1);
}

void solve() {
    for(int i = 1; i <= n; i++)
        if(death[i] == 0) death[i] = n;
    dnc(1, n);
    for(int i = 1; i <= n; i++) {
        res[0] += query(n) - query(a[i]);
        update(a[i], 1);
    }
    for(int i = 1; i <= n; i++)
        update(a[i], -1);
    cout << res[0] << " ";
    for(int i = 1; i <= n - 2; i++) {
        res[i] = res[i - 1] - del[q[i]];
        cout << res[i] << " ";
    }
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        rev[a[i]] = i;
    }
    for(int i = 1; i <= n - 2; i++) {
        cin >> q[i];
        q[i] = rev[q[i]];
        death[q[i]] = i;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}