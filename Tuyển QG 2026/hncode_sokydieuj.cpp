/*
A = 1 + 2^k + 2^(2k) + 2^(3k) + … + 2^((n-1)k)
2^k*A = 2^k + 2^(2k) + 2^(3k) + …. + 2^(nk)
(2^k-1)A = 2^(nk) - 1
A = (2^(nk) - 1)/(2^k-1)

k: do dai day, n: so lan lap
*/
#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
#define MOD 1000000007
using namespace std;

string str;
int k, n, res, sum2;

int pow2(int x, int y) {
    if(y == 0)
        return 1;
    if(y == 1)
        return x;
    int T = pow2(x, y / 2);
    T = (T * T) % MOD;
    if(y & 1) return (T * x) % MOD;
    return T % MOD;
}

int inv(int x) {
    return pow2(x, MOD - 2);
}

void solve() {
    int A = pow2(2, n * k) - 1;
    A = (A * inv(pow2(2, k) - 1)) % MOD;
    if(A < 0)
        A += MOD;
    for(int i = 0; i < k; i++)
        if(str[i] == '0' || str[i] == '5')
            sum2 = (sum2 + pow2(2, i)) % MOD;
    // cout << sum2 << " " << A << "\n";
    res = (sum2 * A) % MOD;
    cout << res;
}

void read() {
    cin >> str >> n;
    k = str.length();
}

void file() {
    if(fopen("TASK.INP", "r")) {
        freopen("TASK.INP", "r", stdin);
        freopen("TASK.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}