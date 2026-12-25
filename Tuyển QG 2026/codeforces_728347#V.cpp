#include <bits/stdc++.h>
#define ll long long
#define MAXX 200005
#define INF 1000000000000000000
using namespace std;

int n, a, b, cntval;
ll m;
ll dp[MAXX], pf[MAXX], f[MAXX], s[MAXX];
ll pfs[MAXX], tong[MAXX], hieu[MAXX];
ll seg1[2 * MAXX], seg2[2 * MAXX];
priority_queue<ll, vector<ll>, greater<ll>> s1[2 * MAXX], s2[2 * MAXX];
priority_queue<ll, vector<ll>, greater<ll>> r1[2 * MAXX], r2[2 * MAXX];
vector<ll> vec;

void update(int pos, ll val, ll seg[]) {
    pos += cntval - 1;
    seg[pos] = val;
    for(pos >>= 1; pos >= 1; pos >>= 1) {
        seg[pos] = min(seg[pos << 1], seg[pos << 1 | 1]);
    }
}

ll query(int l, int r, ll seg[]) {
    if(l > r)
        return INF;
    ll res = INF;
    for(l += cntval - 1, r += cntval - 1; l <= r; l >>= 1, r >>= 1) {
        if(l & 1) res = min(res, seg[l++]);
        if(!(r & 1)) res = min(res, seg[r--]);
    }
    return res;
}

void add(int x) {
    ll v1 = dp[x] - b * pf[x];
    ll v2 = dp[x] + a * s[x];
    s1[tong[x]].push(v1);
    s2[tong[x]].push(v2);
    while(s1[tong[x]].size() && r1[tong[x]].size() && s1[tong[x]].top() == r1[tong[x]].top())
        s1[tong[x]].pop(), r1[tong[x]].pop();
    while(s2[tong[x]].size() && r2[tong[x]].size() && s2[tong[x]].top() == r2[tong[x]].top())
        s2[tong[x]].pop(), r2[tong[x]].pop();
    update(tong[x], s1[tong[x]].top(), seg1);
    update(tong[x], s2[tong[x]].top(), seg2);
}

void remove(int x) {
    ll v1 = dp[x] - b * pf[x];
    ll v2 = dp[x] + a * s[x];
    r1[tong[x]].push(v1);
    r2[tong[x]].push(v2);
    while(s1[tong[x]].size() && r1[tong[x]].size() && s1[tong[x]].top() == r1[tong[x]].top())
        s1[tong[x]].pop(), r1[tong[x]].pop();
    while(s2[tong[x]].size() && r2[tong[x]].size() && s2[tong[x]].top() == r2[tong[x]].top())
        s2[tong[x]].pop(), r2[tong[x]].pop();
    v1 = s1[tong[x]].size() ? s1[tong[x]].top() : INF;
    v2 = s2[tong[x]].size() ? s2[tong[x]].top() : INF;
    update(tong[x], v1, seg1);
    update(tong[x], v2, seg2);
}

void solve() {
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] + f[i];
    pfs[0] = s[0];
    for(int i = 1; i <= n; i++)
        pfs[i] = pfs[i - 1] + s[i];
    for(int i = 0; i <= n; i++) {
        tong[i] = a * s[i] + b * pf[i];
        hieu[i] = b * pf[i] - a * s[i];
        vec.push_back(tong[i]);
    }
    // normalize
    sort(vec.begin(), vec.end());
    vec.erase(unique(vec.begin(), vec.end()), vec.end());
    for(int i = 0; i <= n; i++) {
        tong[i] = lower_bound(vec.begin(), vec.end(), tong[i]) - vec.begin() + 1;
        hieu[i] = lower_bound(vec.begin(), vec.end(), hieu[i]) - vec.begin();
    }
    cntval = vec.size();
    for(int i = 1; i <= 2 * cntval; i++)
        seg1[i] = seg2[i] = INF;
    for(int i = 1; i <= n; i++)
        dp[i] = INF;
    dp[0] = 0;
    add(0);
    int cur = 0;
    for(int r = 1; r <= n; r++) {
        ll tmp = pfs[r - 1] - m;
        while(cur < r && pfs[cur] < tmp) {
            remove(cur);
            ++cur;
        }
        ll v1 = query(1, hieu[r], seg1);
        ll a1 = v1 + b * pf[r];
        ll v2 = query(hieu[r] + 1, cntval, seg2);
        ll a2 = v2 + a * s[r];
        dp[r] = min(a1, a2);
        add(r);
    }
    cout << dp[n];
}

void read() {
    cin >> n >> a >> b >> m;
    for(int i = 1; i <= n; i++)
        cin >> f[i];
    for(int i = 0; i <= n; i++)
        cin >> s[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}