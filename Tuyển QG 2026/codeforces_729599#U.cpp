#include <bits/stdc++.h>
#define ll long long
#define MAXX 1000002
using namespace std;

int n;
ll S, K, res, pf[MAXX];
int c[MAXX], h[MAXX];
int spmn[20][MAXX], spmx[20][MAXX];

int getMax(int l, int r) {
    int lg = __lg(r - l + 1);
    return max(spmx[lg][l], spmx[lg][r - (1 << lg) + 1]);
}

int getMin(int l, int r) {
    int lg = __lg(r - l + 1);
    return min(spmn[lg][l], spmn[lg][r - (1 << lg) + 1]);
}

void solve() {
    for(int i = 1; i <= n; i++) {
        spmn[0][i] = h[i];
        spmx[0][i] = h[i];
    }
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i + (1 << lg) - 1 <= n; i++) {
            spmn[lg][i] = min(spmn[lg - 1][i], spmn[lg - 1][i + (1 << (lg - 1))]);
            spmx[lg][i] = max(spmx[lg - 1][i], spmx[lg - 1][i + (1 << (lg - 1))]);
        }
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] + c[i];
    int l = 0;
    for(int i = 1; i <= n; i++) {
        // check dieu kien mx - mn
        int l = 1, r = i - 1, ans = i;
        // cerr << "check: " << i << "\n";
        while(l <= r) {
            int mid = (l + r) >> 1;
            // cerr << mid << " " << getMax(mid, i) << " " << getMin(mid, i) << "\n";
            if(getMax(mid, i) - getMin(mid, i) <= K) ans = mid, r = mid - 1;
            else l = mid + 1;
        }
        // tim l lon nhat ma pf[i] - pf[l] >= S
        // pf[l] <= pf[i] - S
        l = 1, r = i;
        int ans2 = -1;
        while(l <= r) {
            int mid = (l + r) >> 1;
            if(pf[i] - pf[mid - 1] >= S) ans2 = mid, l = mid + 1;
            else r = mid - 1;
        }
        if(ans2 >= ans)
            res += ans2 - ans + 1;
    }
    cout << res;
}

void read() {
    cin >> n >> S >> K;
    for(int i = 1; i <= n; i++)
        cin >> c[i];
    for(int i = 1; i <= n; i++)
        cin >> h[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}