#include <bits/stdc++.h>
#define int long long
#define MAXX 502
#define INF 1000000000000000000
using namespace std;

int n, res, a[MAXX][MAXX];

void solve() {
    int mid = (n + 1) / 2;
    res = a[mid][mid];

    // nua 1/2
    int DTN = INF, DPN = INF, NTN = INF, NDN = INF;
    for(int i = 1; i <= mid; i++) NTN = min(NTN, a[i][mid]);
    for(int i = mid + 1; i <= n; i++) NDN = min(NDN, a[i][mid]);
    for(int j = 1; j <= mid; j++) DTN = min(DTN, a[mid][j]);
    for(int j = mid + 1; j <= n; j++) DPN = min(DPN, a[mid][j]);
    // nua 1/4
    int TT = INF, TD = INF, PT = INF, PD = INF;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++) {
            if(i <= mid && j <= mid) TT = min(TT, a[i][j]);
            if(i >= mid && j <= mid) TD = min(TD, a[i][j]);
            if(i <= mid && j >= mid) PT = min(PT, a[i][j]);
            if(i >= mid && j >= mid) PD = min(PD, a[i][j]);
        }
    res = min({res, DTN + DPN, NTN + NDN, TT + TD + DPN, TT + PT + NDN, TD + PD + NTN, PT + PD + DTN, TT + TD + PT + PD});
    cout << res << "\n";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            cin >> a[i][j];   
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while(t--) {
        read();
        solve();
    }
}