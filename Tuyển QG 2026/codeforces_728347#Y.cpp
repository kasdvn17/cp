#include <bits/stdc++.h>
#define MAXX 200005
#define BSIZE 450
using namespace std;

struct Node {
    int val, cnt;
};

struct Q {
    int type, l, r, x;
};

int n, q, a[MAXX];
int cnt[BSIZE][MAXX];
Q newQ[MAXX];
Node seg[4 * MAXX];
vector<int> vec;

Node merge(Node x, Node y) {
    if(x.val == y.val) {
        return {x.val, x.cnt + y.cnt};
    } else {
        if(x.cnt > y.cnt) return {x.val, x.cnt - y.cnt};
        return {y.val, y.cnt - x.cnt};
    }
}

void build(int idx, int l, int r) {
    if(l == r) {
        seg[idx] = {a[l], 1};
        return;
    }
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void update(int idx, int l, int r, int pos, int val) {
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx] = {val, 1};
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, pos, val);
    update(2 * idx + 1, mid + 1, r, pos, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int s, int e) {
    if(l > e || r < s) return {0, 0};
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void op1(int i, int x) {
    int id = (i + BSIZE - 1) / BSIZE;
    if(a[i] > 0)
        cnt[id][a[i]]--;
    cnt[id][x]++;
    a[i] = x;
}

int op2(int l, int r, int tar) {
    int res = 0;
    for(int le = 1; le <= n; le += BSIZE) {
        int re = min(le + BSIZE - 1, n);
        int lb = max(l, le), rb = min(r, re);
        if(lb > rb)
            continue;
        if(lb == le && rb == re)
            res += cnt[(le + BSIZE - 1) / BSIZE][tar];
        else for(int i = lb; i <= rb; i++)
            res += (a[i] == tar);
    }
    return res;
}

void normalize() {
    for(int i = 1; i <= q; i++) {
        if(newQ[i].type == 1) vec.push_back(newQ[i].r);
        else vec.push_back(newQ[i].x);
    }
    sort(vec.begin(), vec.end());
    vec.erase(unique(vec.begin(), vec.end()), vec.end());
    for(int i = 1; i <= q; i++) {
        auto tar = newQ[i].type == 1 ? &newQ[i].r : &newQ[i].x;
        *tar = lower_bound(vec.begin(), vec.end(), *tar) - vec.begin() + 1;
    }
    for(int i = 1; i <= n; i++) {
        auto v = lower_bound(vec.begin(), vec.end(), a[i]);
        if(v != vec.end() && (*v) == a[i])
            a[i] = v - vec.begin() + 1;
        else
            a[i] = 0;
    }
}

void solve() {
    build(1, 1, n);
    for(int _ = 1;  _ <= q; _++) {
        int t, x, y;
        cin >> t >> x >> y;
        if(t == 1) {
            // a[x] => y
            update(1, 1, n, x, y);
            newQ[_] = {1, x, y, 0};
        } else {
            Node v = query(1, 1, n, x, y);
            newQ[_] = {2, x, y, v.val};
        }
    }
    normalize();
    for(int le = 1; le <= n; le += BSIZE) {
        int re = min(le + BSIZE - 1, n);
        int id = (le + BSIZE - 1) / BSIZE;
        for(int i = le; i <= re; i++)
            if(a[i] > 0) cnt[id][a[i]]++;
    }
    for(int _ = 1; _ <= q; _++) {
        auto [type, l, r, x] = newQ[_];
        if(type == 1) op1(l, r);
        else {
            int v = op2(l, r, x);
            int zz = (r - l + 1) / 2;
            if(v > zz) cout << vec[x - 1] << "\n";
            else cout << "-1\n";
        }
    }
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

void file() {
    if(fopen("TASK.INP", "r")) {
        freopen("TASK.INP", "r", stdin);
        freopen("TASK.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}