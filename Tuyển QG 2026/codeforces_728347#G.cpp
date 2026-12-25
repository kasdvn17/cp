#include <bits/stdc++.h>
#define MAXX 1000002
using namespace std;

int n, a[MAXX], cnt[MAXX];
int res = 0, countdiff = 0;

void check(int l, int r, int mid, int currm) {
    int pointl = mid, pointr = mid + 1;
    while(pointl >= l && a[pointl] == currm) pointl--;
    while(pointr <= r && a[pointr] == currm) pointr++;
    if(pointl < l || pointr > r || a[pointl] >= a[pointr])
        return;
    int bl = pointl, br = pointr;
    int prev = a[pointl];
    for(int i = pointl - 1; i >= l; i--) {
        if(a[i] == currm)
            continue;
        if(a[i] < prev) {
            prev = a[i];
            bl = i;
        } else
            break;
    }
    prev = a[pointr];
    for(int i = pointr + 1; i <= r; i++) {
        if(a[i] == currm)
            continue;
        if(a[i] > prev) {
            prev = a[i];
            br = i;
        } else
            break;
    }
    res = max(res, br - bl + 1);
}

void dnc(int l, int r) {
    if(l > r)
        return;
    if(r - l <= 1) {
        if(countdiff > 1)
            res = max(res, 1);
        return;
    }
    int mid = (l + r) >> 1;
    dnc(l, mid);
    dnc(mid + 1, r);
    int gl = l - 1, gr = r + 1;
    // diem ben trai
    for(int i = mid; i >= l; i--) {
        if(a[i] >= a[i + 1]) {
            gl = i;
            break;
        }
    }
    // diem ben phai
    for(int i = mid + 1; i <= r; i++) {
        if(a[i] <= a[i - 1]) {
            gr = i;
            break;
        }
    }
    // th tu gl + 1 => gr - 1 hop le
    if(a[mid] < a[mid + 1] && countdiff >= 3)
        res = max(res, gr - gl - 1);
    vector<int> tries;
    if(gl >= l)
        check(l, r, mid, a[gl]), check(l, r, mid, a[gl + 1]);
    if(gr <= r)
        check(l, r, mid, a[gr]), check(l, r, mid, a[gr - 1]);
}

void solve() {
    res = 0;
    dnc(1, n);
    cout << res << "\n";
    countdiff = 0;
    for(int i = 1; i <= n; i++)
        if(cnt[a[i]] != 0) cnt[a[i]] = 0;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        cnt[a[i]]++;
        if(cnt[a[i]] == 1)
            countdiff++;
    }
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