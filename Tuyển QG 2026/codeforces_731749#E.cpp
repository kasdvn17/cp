#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
#define ll long long
#define MAXX 30002
using namespace std;

int n, a[MAXX][11], lg[2050];
ll dp[2][4][2050], sum[2050];
vector<int> submask[2050];

void precompute() {
    submask[0].push_back(0);
    for(int mask = 1; mask < (1ll << 11); mask++) {
        for(auto x : submask[mask - (mask & (-mask))]) {
            submask[mask].push_back(x);
        }
        for(auto x : submask[mask - (mask & (-mask))]) {
            submask[mask].push_back(x ^ (mask & (-mask)));
        }
    }
    for(int i = 2; i <= (1ll << 11); i++)
        lg[i] = lg[i / 2] + 1;
}

void solve() {
    for(int i = 0; i <= 3; i++)
        for(int j = 0; j < (1ll << 11); j++)
            dp[0][i][j] = -1e18;
    dp[0][0][0] = 0;
    for(int i = 1; i <= n; i++) {
        for(int mask = 1; mask < (1ll << 11); mask++) {
            sum[mask] = sum[mask - (mask & (-mask))] + a[i][lg[mask & (-mask)]];
            dp[1][1][mask] = max(dp[1][1][mask], sum[mask]);
        }
        for(int j = 2; j <= 3; j++)
            for(int mask = 1; mask < (1ll << 11); mask++)
                for(auto sbmask : submask[mask])
                    dp[1][j][mask] = max(dp[1][j][mask], dp[0][j - 1][sbmask] + sum[mask ^ sbmask]);
        for(int j = 0; j <= 3; j++)
            for(int mask = 0; mask < (1ll << 11); mask++)
                dp[0][j][mask] = dp[1][j][mask];
    }
    cout << max({dp[0][1][2047], dp[0][2][2047], dp[0][3][2047]});
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        for(int j = 0; j < 11; j++)
            cin >> a[i][j];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    if(fopen("acm.inp", "r")) {
        freopen("acm.inp", "r", stdin);
        freopen("acm.out", "w", stdout);
    }

    precompute();
    read();
    solve();
}