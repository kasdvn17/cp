#include <bits/stdc++.h>
#define ll long long
#define int __int128_t
#define MAXX 24
#define MOD 1000000007
using namespace std;

ll n, s, c[MAXX];
int res = 0;

int pow2(int a, int b) {
    if(b == 0)
        return 1;
    if(b == 1)
        return a % MOD;
    int T = pow2(a, b / 2);
    T = (T * T) % MOD;
    if(b & 1)
        return (T * a) % MOD;
    else
        return T;
}

int inv(int x) {
    return pow2(x % MOD, MOD - 2);
}

int calc(int n, int s) {
    // so tre em - so keo
    // C(n, k) => C(n + s - 1, n - 1)
    // (n + s - 1)! / ((n - 1)! * s!)
    // s * (s + 1) * (s + 2) * ... * (n + s - 1) / (n - 1)!
    if(n == 1) return 1;
    int v1 = s + 1;
    for(int i = s + 2; i <= n + s - 1; i++)
        v1 = ((v1 * (i % MOD)) % MOD + MOD) % MOD;
    for(int i = 1; i <= n - 1; i++)
        v1 = (v1 * inv(i)) % MOD;
    return v1;
}

void bt(int idx, int sz, int sum) {
    if(sum < 0)
        return;
    if(idx == n + 1) {
        if(sz & 1)
            res = ((res - calc(n, sum)) % MOD + MOD) % MOD;
        else
            res = (res + calc(n, sum)) % MOD;
        return;
    }

    bt(idx + 1, sz, sum);
    bt(idx + 1, sz + 1, sum - c[idx] - 1);
}

void solve() {
    bt(1, 0, s);
    res %= MOD;
    if(res < 0)
        res += MOD;
    ll re2 = res;
    cout << re2;
}

void read() {
    cin >> n >> s;
    for(int i = 1; i <= n; i++)
        cin >> c[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}