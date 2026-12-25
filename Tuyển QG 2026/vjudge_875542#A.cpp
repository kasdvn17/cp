#include <bits/stdc++.h>
#define int long long
#define MAXX 3002
using namespace std;

int n, res = 1, a[MAXX];

void check(int l, int r, int idxmid) {
    int v1 = idxmid - l;
    int v2 = r - idxmid;
    int v = 0;
    if(v1 < v2) v = 2 * (v1 + 1);
    else if(v1 == v2) v = v1 + v2 + 1;
    else if(v1 > v2) v = v2 + v2 + 1;
    res = max(res, v);
}

void solve() {
    res = 1;
    sort(a + 1, a + n + 1);
    for(int r = 1; r <= n; r++) {
        for(int l = r - 1; l >= 1; l--) {
            int mx = a[r], mn = a[l];
            int mval = (mn + mx) / 2;
            if((mn + mx) & 1)
                continue;
            int lo = lower_bound(a + 1, a + n + 1, mval) - a;
            if(lo < l || lo > r || a[lo] != mval)
                continue;
            int hi = upper_bound(a + 1, a + n + 1, mval) - a - 1;
            if(hi < l || hi > r || a[hi] != mval)
                continue;
            int mid = (l + r) / 2;
            int v1 = max(lo, min(hi, mid));
            mid = (l + r + 1) / 2;
            int v2 = max(lo, min(hi, mid));
            check(l, r, v1);
            check(l, r, v2);
        }
    }
    cout << res << "\n";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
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