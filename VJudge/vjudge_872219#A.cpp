// C(m + n - 1, n - 1)
#include <bits/stdc++.h>
#define int long long
#define MAXX 4000005
#define MOD 1000000007
using namespace std;

int n, m, fact[MAXX];

int pow2(int x, int y) {
    if(y == 0)
        return 1;
    if(y == 1)
        return x;
    int T = pow2(x, y / 2);
    T = (T * T) % MOD;
    if(y & 1)
        return (T * x) % MOD;
    else
        return T;
}

int inv(int x) {
    return pow2(x, MOD - 2);
}

int C(int n, int k) {
    return ((fact[n] * inv(fact[k])) % MOD * inv(fact[n - k])) % MOD;
}

void solve() {
    fact[0] = 1;
    for(int i = 1; i <= m + n; i++)
        fact[i] = (fact[i - 1] * i) % MOD;
    cout << C(m + n - 1, n - 1);
}

void read() {
    cin >> n >> m;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}