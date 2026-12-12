#include <bits/stdc++.h>
#define int long long
#define MAXX 1000002
using namespace std;

int n, a[MAXX];
int dp[1026], res;

void solve() {
    res = 0;
    for(int mask = 0; mask < 1024; mask++)
        dp[mask] = 0;
    for(int i = 1; i <= n; i++) {
        int v = 0;
        while(a[i] > 0) {
            int z = a[i] % 10;
            v |= 1 << z;
            a[i] /= 10;
        }
        dp[v]++;
    }
    for (int bit = 0; bit < 10; bit++)
        for (int mask = 0; mask < 1024; mask++)
            if ((mask & (1 << bit)) == 0)
                dp[mask] += dp[mask | (1 << bit)];
    for(int mask = 1; mask < 1024; mask++) {
        if(dp[mask] <= 1)
            continue;
        int toadd = dp[mask] * (dp[mask] - 1) / 2;
        int cnt = __builtin_popcount(mask);
        // cout << mask << " " << cnt << " " << toadd << "\n";
        if(cnt & 1) res += toadd;
        else res -= toadd;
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