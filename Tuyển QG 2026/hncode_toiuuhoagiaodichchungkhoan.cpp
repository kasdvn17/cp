#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, k, a[MAXX];

pair<int, int> check(int lambda) {
    pair<int, int> dp0 = {0, 0}, dp1 = {-1e18, 0};
    for(int i = 1; i <= n; i++) {
        pair<int, int> nxt0 = max(dp0, {dp1.first + a[i], dp1.second});
        pair<int, int> nxt1 = max(dp1, {dp0.first - lambda - a[i], dp0.second + 1});
        dp0 = nxt0;
        dp1 = nxt1;
    }
    return dp0;
}

void solve() {
    pair<int, int> _chk0 = check(0);
    if(_chk0.second <= k) {
        cout << _chk0.first;
        return;
    }
    int l = 1, r = 1e18, ans = -1;
    while(l <= r) {
        int mid = (l + r) >> 1;
        pair<int, int> rchk = check(mid);
        if(rchk.second <= k) ans = mid, r = mid - 1;
        else l = mid + 1;
    }
    pair<int, int> fchk = check(ans);
    cout << fchk.first + ans * k;
}

void read() {
    cin >> n >> k;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}