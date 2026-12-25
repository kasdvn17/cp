#include <bits/stdc++.h>
#define int long long
#define MOD 1000000007
#define MAXX 100005
using namespace std;

int n, m, res;
int fact[MAXX];

int pow2(int x, int y) {
    if(x == 1)
        return 1;
    if(y == 0)
        return 1;
    if(y == 1)
        return (x % MOD);
    int tmp = pow2(x, y / 2);
    tmp = (tmp * tmp) % MOD;
    if(y & 1)
        return (tmp * x) % MOD;
    else
        return tmp;
}

int inv(int x) {
    return pow2(x, MOD - 2);
}

int C(int k, int n) {
    return ((fact[n] * inv(fact[k])) % MOD * inv(fact[n - k])) % MOD;
}

void solve() {
    if(n < m)
        swap(n, m);
    fact[0] = 1;
    for(int i = 1; i <= m; i++)
        fact[i] = (fact[i - 1] * i) % MOD;
    res = pow2(pow2(2, m) - 1, n);
    for(int j = 1; j <= m; j++) {
        int v = 1;
        v = (C(j, m) * pow2((pow2(2, m - j) - 1), n)) % MOD;
        v = (v + MOD) % MOD;
        if(j % 2 == 0) res = (res + v) % MOD;
        else res = (res - v) % MOD;
    }
    cout << (res + MOD) % MOD;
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