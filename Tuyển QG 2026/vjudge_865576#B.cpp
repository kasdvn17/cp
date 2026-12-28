#include <bits/stdc++.h>
#define int long long
#define MAXX 300005
#define MOD 1000000007
using namespace std;

int n, a[MAXX], pf[MAXX];
int dp[MAXX], tot[2][70];

void add(int idx) {
    for(int zz = 0; zz < 64; zz++)
        if(pf[idx] >> zz & 1) tot[1][zz] = (tot[1][zz] + dp[idx]) % MOD;
        else tot[0][zz] = (tot[0][zz] + dp[idx]) % MOD;
}

void solve() {
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] ^ a[i];
    dp[0] = 1;
    add(0);
    // for(int i = 0; i < 64; i++)
        // tot[0][i] = tot[1][i] = 1;
    for(int i = 1; i <= n; i++) {
        // pf[i] ^ pf[j] ra 1 khi 2 bit doi nhau
        for(int zz = 0; zz < 64; zz++) {
            int bt = !(pf[i] >> zz & 1);
            int vv = (1ll << zz) % MOD;
            vv = (vv * tot[bt][zz]) % MOD;
            dp[i] = (dp[i] + vv) % MOD;
        }
        add(i);
        // for(int j = 0; j < i; j++)
            // dp[i] = (dp[i] + dp[j] * (pf[i] ^ pf[j])) % MOD;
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