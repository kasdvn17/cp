#include <bits/stdc++.h>
#define ll long long
using namespace std;

ll a, b, k;
int x[20];
ll dp[2][20][2][7][9][2][2][2][2];

ll f(int idx, bool smaller, bool leadzero, int r7, int r9, bool h3, bool h5, bool h7, bool h9) {
    if(idx < 0) {
        if(leadzero || (h3 && !(r9 % 3)) || (h7 && !r7) || (h9 && !r9))
            return 0;
        return 1;
    }
    ll &memo = dp[smaller][idx][leadzero][r7][r9][h3][h5][h7][h9];
    if(memo != -1) return memo;
    int lim = (smaller ? 9 : x[idx]);
    memo = 0;
    for(int digit = 0; digit <= lim; digit++) {
        if(digit != 0 && (digit % 2 == 0 || digit == 1)) continue;
        if(leadzero == false && digit == 0)
            continue;
        if(idx == 0 && digit == 5)
            continue;
        bool lz = leadzero;
        if(leadzero == true && digit != 0) lz = false;
        bool _h3 = h3, _h5 = h5, _h7 = h7, _h9 = h9;
        int _r7 = r7, _r9 = r9;
        if(digit == 3) _h3 = true;
        if(digit == 5) _h5 = true;
        if(digit == 7) _h7 = true;
        if(digit == 9) _h9 = true;
        _r7 = (r7 * 10 + digit) % 7;
        _r9 = (r9 * 10 + digit) % 9;
        memo += f(idx - 1, smaller || (digit < lim), lz, _r7, _r9, _h3, _h5, _h7, _h9);
    }
    return memo;
}

ll query(ll X) {
    int n = 0;
    x[n] = 0;
    while(X > 0) {
        x[n++] = X % 10;
        X /= 10;
    }
    memset(dp, -1, sizeof(dp));
    return f(n - 1, 0, 1, 0, 0, 0, 0, 0, 0);
}

void solve() {
    ll v = query(a - 1);
    if(query(b) - v < k) {
        cout << "-1\n";
        return;
    }
    ll lo = a, hi = b, ans = -1;
    while(lo <= hi) {
        ll mid = (lo + hi) >> 1;
        if(query(mid) - v >= k) ans = mid, hi = mid - 1;
        else lo = mid + 1;
    }
    cout << ans << "\n";
}

void read() {
    cin >> a >> b >> k;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int q;
    cin >> q;
    while(q--) {
        read();
        solve();
    }
}