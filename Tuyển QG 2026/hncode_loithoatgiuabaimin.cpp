#include <bits/stdc++.h>
#define ll long long
#define int __int128_t
#define MAXX 200005
#define MAX1 200005
#define MOD 1000000007
using namespace std;

ll r, c, k;
int dp[MAXX], invfact[5 * MAXX], fact[5 * MAX1];
pair<ll, ll> cords[MAXX];

int pow2(int x, int y) {
    if(y == 0)
        return 1;
    if(y == 1)
        return x;
    int T = pow2(x, y / 2);
    T = (T * T) % MOD;
    if(y & 1) return (T * x) % MOD;
    return T;
}

int inv(int x) {
    return pow2(x, MOD - 2);
}

int C(int k, int n) {
    return ((fact[n] * invfact[k]) % MOD * invfact[n - k]) % MOD;
}

int calc(int x1, int y1, int x2, int y2) {
    x2 = x2 - x1 + 1, y2 = y2 - y1 + 1;
    return C(x2 - 1, x2 + y2 - 2);
}

void solve() {
    fact[0] = 1;
    for(int i = 1; i <= r + c; i++)
        fact[i] = (fact[i - 1] * i) % MOD;
    for(int i = 0; i <= r + c; i++)
        invfact[i] = inv(fact[i]);
    sort(cords + 1, cords + k + 1);
    cords[k + 1] = {r, c};
    for(int i = 1; i <= k + 1; i++) {
        int r = cords[i].first, c = cords[i].second;
        dp[i] = calc(1, 1, r, c);
        for(int j = 1; j < i; j++) {
            int r1 = cords[j].first, c1 = cords[j].second;
            int v1 = (dp[j] * calc(r1, c1, r, c)) % MOD;
            dp[i] = ((dp[i] - v1) % MOD + MOD) % MOD;
        }
    }
    ll res = dp[k + 1];
    cout << res;
}

void read() {
    cin >> r >> c >> k;
    for(int i = 1; i <= k; i++)
        cin >> cords[i].first >> cords[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}