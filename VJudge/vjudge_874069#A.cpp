#include <bits/stdc++.h>
#define int long long
#define MAXX 20002
using namespace std;

struct Dis {
    int w, d;
};

int n, res = 1e18, pfw[MAXX], pfd[MAXX];
int dp1[MAXX], dp2[MAXX];
int pf2[MAXX];
Dis a[MAXX];

int cost(int l, int r) {
    return pf2[r] - pf2[l] - pfw[l] * (pfd[r] - pfd[l]);
}

void dnc(int l, int r, int optL, int optR) {
    if(l > r) return;
    int mid = (l + r) >> 1, best = -1;
    dp2[mid] = 1e18;
    for(int j = optL; j <= min(optR, mid - 1); j++) {
        int val = dp1[j] + cost(j, mid - 1);
        if(val < dp2[mid]) {
            dp2[mid] = val;
            best = j;
        }
    }
    dnc(l, mid - 1, optL, best);
    dnc(mid + 1, r, best, optR);
}

void solve() {
    for(int i = 1; i <= n; i++)
        pfw[i] = pfw[i - 1] + a[i].w;
    for(int i = 1; i <= n; i++)
        pfd[i] = pfd[i - 1] + a[i].d;
    for(int i = 1; i <= n; i++)
        pf2[i] = pf2[i - 1] + pfw[i] * a[i].d;
    for(int i = 1; i <= n; i++)
        dp1[i] = cost(0, i - 1);
    dnc(2, n, 1, n - 1);
    for(int i = 2; i <= n; i++)
        res = min(res, dp2[i] + cost(i, n));
    cout << res;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i].w >> a[i].d;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}