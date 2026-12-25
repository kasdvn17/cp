#include <bits/stdc++.h>
#define int long long
#define MAXX 200002
using namespace std;

int n, res, a[MAXX];
int P[20];
vector<pair<int, int>> vec;
// a[i] + a[j] co dang X * (10^{len(X)} + 1)
// high >= (a[i] + a[j]) / tar >= low
// high * tar >= a[i] + a[j] >= low * tar
// high * tar - a[j] >= a[i] >= low * tar - a[j]

void process(int len) {
    int low = P[len - 1], high = P[len] - 1;
    int tar = P[len] + 1;
    int anss = 0;
    vec.clear();
    for(int i = 1; i <= n; i++)
        vec.push_back({a[i] % tar, a[i]});
    sort(vec.begin(), vec.end());
    for(int i = 1; i <= n; i++) {
        int curmod = a[i] % tar;
        int need = tar - curmod;
        if(need == tar) need = 0;
        int l = low * tar - a[i], r = high * tar - a[i];
        auto low = lower_bound(vec.begin(), vec.end(), make_pair(need, l));
        auto high = upper_bound(vec.begin(), vec.end(), make_pair(need, r));
        anss += max(0ll, (int)(high - low));
        if(curmod == need && a[i] >= l && a[i] <= r)
            anss--;
    }
    res += anss;
}

void solve() {
    P[1] = 1;
    for(int i = 2; i <= 15; i++)
        P[i] = P[i - 1] * 10;
    for(int i = 2; i <= 10; i++)
        process(i);
    cout << res / 2;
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