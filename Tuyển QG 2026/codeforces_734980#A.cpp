#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct NW {
    int idx, l, r;
};

int n, m, cnt;
int seg[4 * MAXX];
int dp[MAXX];
multiset<pair<int, int>> has;
pair<int, int> segs[MAXX];

bool cmp(pair<int, int> x, pair<int, int> y) {
    if(x.second != y.second) return x.second < y.second;
    return x.first < y.first;
}

void update(int idx, int l, int r, int pos, int val) {
    if(r < pos || l > pos)
        return;
    if(l == r) {
        seg[idx] = max(seg[idx], val);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, pos, val);
    update(2 * idx + 1, mid + 1, r, pos, val);
    seg[idx] = max(seg[2 * idx], seg[2 * idx + 1]);
}

int query(int idx, int l, int r, int s, int e) {
    if(l > e || r < s)
        return -1;
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return max(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    memset(seg, -1, sizeof(seg));
    sort(segs + 1, segs + m + 1, cmp);
    int idx = 1, pointleft = 0;
    update(1, 0, n, 0, 0);
    for(int r = 1; r <= n + 1; r++) {
        while(idx <= m && segs[idx].second == r - 1) {
            auto v = has.find(segs[idx]);
            if(v != has.end())
                has.erase(v);
            pointleft = max(pointleft, segs[idx].first);
            idx++;
        }
        int farthest = r - 1;
        if(has.size()) farthest = min(farthest, has.begin()->first - 1);
        if(pointleft > farthest) {
            dp[r] = -1;
            update(1, 0, n, r, dp[r]);
            continue;
        }
        dp[r] = query(1, 0, n, pointleft, farthest) + 1;
        if(dp[r] == 0) {
            dp[r] = -1;
            update(1, 0, n, r, dp[r]);
            continue;
        } else update(1, 0, n, r, dp[r]);
    }
    if(dp[n + 1] - 1 >= 0) cout << dp[n + 1] - 1;
    else cout << -1;
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++)
        cin >> segs[i].first >> segs[i].second, has.insert({segs[i].first, segs[i].second});
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}