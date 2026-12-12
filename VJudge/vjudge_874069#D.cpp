#include <bits/stdc++.h>
#define MAXX 1000002
#define BITS 22
#define MXMASK (1 << BITS)
using namespace std;

int n, a[MAXX];
int dp[MXMASK];

int rev(int x) {
    int res = 0;
    for(int z = 0; z < BITS; z++) {
        int vv = x >> z & 1;
        if(vv == 0) res |= 1 << z;
    }
    return res;
}

void solve() {
    for(int i = 1; i <= n; i++)
        dp[a[i]] = max(dp[a[i]], i);
    for (int bit = 0; bit < BITS; bit++)
        for (int mask = 0; mask < MXMASK; mask++)
            if ((mask & (1 << bit)))
                dp[mask] = max(dp[mask], dp[mask ^ (1 << bit)]);
    for(int i = 1; i <= n; i++) {
        int tar = dp[rev(a[i])];
        // cout << a[i] << " " << rev(a[i]) << "\n";
        if(tar == 0) cout << "-1 ";
        else cout << a[tar] << " ";
    }
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}