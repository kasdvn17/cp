#include <bits/stdc++.h>
#define ll long long
#define MAXX 1000000
using namespace std;

int m, n, q, a[MAXX + 5], b[MAXX + 5], d[MAXX + 5];
int occA[MAXX + 5], occB[MAXX + 5];
int cntA[MAXX + 5], cntB[MAXX + 5];
ll ans[MAXX + 5];

void solve() {
    for(int d = 1; d <= MAXX; d++)
        for(int mul = d; mul <= MAXX; mul += d) {
            cntA[d] += occA[mul];
            cntB[d] += occB[mul];
        }
    for(int d = MAXX; d >= 1; d--) {
        ans[d] = 1ll * cntA[d] * cntB[d];
        for(int mul = 2 * d; mul <= MAXX; mul += d)
            ans[d] -= ans[mul];
    }
    for(int i = 1; i <= q; i++)
        cout << ans[d[i]] << " ";
}

void read() {
    cin >> m >> n >> q;
    for(int i = 1; i <= m; i++)
        cin >> a[i], occA[a[i]]++;
    for(int i = 1; i <= n; i++)
        cin >> b[i], occB[b[i]]++;
    for(int i = 1; i <= q; i++)
        cin >> d[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}