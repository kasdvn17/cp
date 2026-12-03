#include <bits/stdc++.h>
#define int long long
#define MAXX 300005
#define MOD 1000000007
using namespace std;

int n, a[MAXX], pf[MAXX];
int dp[MAXX];

void solve() {
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] ^ a[i];
    dp[0] = 1;
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= i; j++)
            dp[i] = (dp[i] + dp[j - 1] * (pf[i] ^ pf[j - 1])) % MOD;
    }
    cout << dp[n];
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