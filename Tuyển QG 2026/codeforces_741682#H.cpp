#include <bits/stdc++.h>
#define int long long
#define MAXX 500005
using namespace std;

struct Q {
    int t, x, y;
};

struct Node {
    int cnt, tong;
    // tong la cac diem * cnt
};

Node merge(Node x, Node y) {
    return {x.cnt + y.cnt, x.tong + y.tong};
}

int n, q, a[MAXX], b[MAXX];
int hmd[MAXX];
Node seg[8 * MAXX];
Q queries[MAXX];
vector<int> normz;

void build(int idx, int l, int r) {
    if(l == r) {
        seg[idx] = {hmd[l], normz[l - 1] * hmd[l]};
        return;
    }
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void update(int idx, int l, int r, int pos, int cnt) {
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx].cnt += cnt;
        seg[idx].tong += normz[l - 1] * cnt;
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, pos, cnt);
    update(2 * idx + 1, mid + 1, r, pos, cnt);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int s, int e) {
    if(l > e || r < s)
        return {0, 0};
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    for(int i = 1; i <= n; i++)
        hmd[a[i]] += b[i];
    build(1, 1, normz.size());
    for(int i = 1; i <= q; i++) {
        auto [t, x, y] = queries[i];
        if(t == 1) {
            update(1, 1, normz.size(), a[x], -b[x]);
            a[x] = y;
            update(1, 1, normz.size(), a[x], b[x]);
        } else if(t == 2) {
            int diff = y - b[x];
            b[x] = y;
            update(1, 1, normz.size(), a[x], diff);
        } else {
            // tim thang dau tien ma suffix sum cnt cua no <= x
            int l = 1, r = normz.size(), ans = -1;
            while(l <= r) {
                int mid = (l + r) >> 1;
                Node v = query(1, 1, normz.size(), mid, normz.size());
                if(v.cnt <= x) ans = mid, r = mid - 1;
                else l = mid + 1;
            }
            if(ans == -1) {
                cout << x * normz.back() << "\n";
                continue;
            }
            Node v = query(1, 1, normz.size(), ans, normz.size());
            if(ans == 1) {
                if(v.cnt == x) cout << v.tong << "\n";
                else cout << "-1\n";
                continue;
            }
            int rmn = x - v.cnt;
            if(rmn != 0) v.tong += rmn * normz[ans - 2];
            cout << v.tong << "\n";
        }
    }
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i] >> b[i];
    cin >> q;
    for(int i = 1; i <= q; i++) {
        int t, x, y = 0;
        cin >> t >> x;
        if(t <= 2) cin >> y;
        queries[i] = {t, x, y};
    }
}

void normzalize() {
    for(int i = 1; i <= n; i++)
        normz.push_back(a[i]);
    for(int i = 1; i <= q; i++)
        if(queries[i].t == 1) normz.push_back(queries[i].y);
    sort(normz.begin(), normz.end());
    normz.erase(unique(normz.begin(), normz.end()), normz.end());
    for(int i = 1; i <= n; i++)
        a[i] = lower_bound(normz.begin(), normz.end(), a[i]) - normz.begin() + 1;
    for(int i = 1; i <= q; i++)
        if(queries[i].t == 1) queries[i].y = lower_bound(normz.begin(), normz.end(), queries[i].y) - normz.begin() + 1;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    normzalize();
    solve();
}