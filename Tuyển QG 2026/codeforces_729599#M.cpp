#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, m, w, h[MAXX];
int cnt[MAXX];

bool check(int height) {
    for(int i = 1; i <= n; i++)
        cnt[i] = 0;
    int curadd = 0, rmn = m, tot = 0;
    queue<int> q;
    for(int i = 1; i <= n; i++) {
        int need = height - h[i] - curadd;
        if(need > 0) {
            int ok = (need + w - 1) / w;
            if(rmn < ok)
                return false;
            curadd += ok * w;
            rmn -= ok;
            cnt[i] += ok;
            tot += ok;
        }
        int tar = i - w;
        if(tar >= 1) tot -= cnt[tar];
        curadd -= tot;
    }
    return true;
}

void solve() {
    int l = 1, r = 1e18, ans = l;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(check(mid))
            ans = mid, l = mid + 1;
        else
            r = mid - 1;
    }
    cout << ans;
}

void read() {
    cin >> n >> m >> w;
    for(int i = 1; i <= n; i++)
        cin >> h[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}