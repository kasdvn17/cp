#include <bits/stdc++.h>
#define int long long
#define MAXX 500005
using namespace std;

int n, q, a[MAXX];
int lef[MAXX], rig[MAXX]; // vi tri trai cung, phai cung ma max = a[i]
int sp[20][MAXX], sp1[20][MAXX], sp2[20][MAXX];
vector<pair<int, int>> allv;

int queryMax(int l, int r, int sp[20][MAXX]) {
    if(l > r) return 0;
    int lg = __lg(r - l + 1);
    return max(sp[lg][l], sp[lg][r - (1 << lg) + 1]);
}

void solve() {
    allv.clear();
    for(int i = 1; i <= n; i++) {
        sp[0][i] = a[i];
        allv.push_back({a[i], i});
    }
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i + (1 << lg) - 1 <= n; i++)
            sp[lg][i] = max(sp[lg - 1][i], sp[lg - 1][i + (1 << (lg - 1))]);
    sort(allv.begin(), allv.end());
    int l = 0;
    while(l < allv.size()) {
        int r = l;
        while(r < allv.size() && allv[r].first == allv[l].first)
            r++;
        r--;
        // tu l den r
        for(int i = l; i <= r; i++) {
            int lo = l, hi = i, idx = allv[i].second;
            lef[idx] = idx;
            while(lo <= hi) {
                int mid = (lo + hi) >> 1;
                if(queryMax(allv[mid].second, idx, sp) == a[idx]) lef[idx] = allv[mid].second, hi = mid - 1;
                else lo = mid + 1;
            }
            lo = i, hi = r;
            rig[idx] = idx;
            while(lo <= hi) {
                int mid = (lo + hi) >> 1;
                if(queryMax(idx, allv[mid].second, sp) == a[idx]) rig[idx] = allv[mid].second, lo = mid + 1;
                else hi = mid - 1;
            }
        }
        l = r + 1;
    }
    for(int i = 1; i <= n; i++) {
        sp1[0][i] = a[i] * (rig[i] - i);
        sp2[0][i] = a[i] * (i - lef[i]);
    }
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i + (1 << lg) - 1 <= n; i++) {
            sp1[lg][i] = max(sp1[lg - 1][i], sp1[lg - 1][i + (1 << (lg - 1))]);
            sp2[lg][i] = max(sp2[lg - 1][i], sp2[lg - 1][i + (1 << (lg - 1))]);
        }
    int lastans = 0, r;
    int totans = 0;
    cin >> l >> r;
    for(int i = 1; i <= q; i++) {
        // cout << i << " " << l << " " << r << "\n";
        // xu ly
        int mxv = queryMax(l, r, sp);
        int foc = lower_bound(allv.begin(), allv.end(), make_pair(mxv, l))->second;
        int loc = prev(upper_bound(allv.begin(), allv.end(), make_pair(mxv, r)))->second;
        // cout << mxv << " " << foc << " " << loc << " " << queryMax(l, foc - 1, sp1) << " " << queryMax(loc + 1, r, sp2) << " x\n";
        lastans = max({mxv * (loc - foc), queryMax(l, foc - 1, sp1), queryMax(loc + 1, r, sp2)});
        // xu ly xong
        // cout << lastans << "\n";
        totans ^= lastans + i;
        int v1 = ((l + 37 * lastans) % n) + 1;
        int v2 = ((l + r + 53 * lastans) % n) + 1;
        l = min(v1, v2);
        r = max(v1, v2);
    }
    cout << totans << "\n";
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    read();
    solve();
}