#include <bits/stdc++.h>
#define MAXX 100001
#define MAX2 1001
using namespace std;

int n, res;
short mx, mn, a[MAXX];
short f[MAXX][MAX2];
stack<short> stmx, stmn;

void solve() {
    for(int r = 1; r <= n; r++) {
        for(int j = 0; j <= mx; j++) {

        }
    }
    cout << res;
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
