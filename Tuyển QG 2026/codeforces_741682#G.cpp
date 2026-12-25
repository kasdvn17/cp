#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

// type 1: S[i] >= x, T[i] >= y
// type 2: S[i] + T[i] >= x, S[i] < y
// type 3: S[i] + T[i] >= x, T[i] < y
// type 4: S[i] + T[i] >= x (k can)

struct Q {
    int type;
    int x, y, del;
    int idx;
};

struct C {
    int s, t, d;
    int ns, nt, nd;
};

int n, q;
int ans[MAXX], seg[8 * MAXX];
C tsinh[MAXX];
vector<int> norms, normt, normd;
vector<Q> queries[2]; // 0 la type 1; 1 la type 2, 3

void update(int idx, int l, int r, int pos, int val, int seg[8 * MAXX]) {
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx] += val;
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, pos, val, seg);
    update(2 * idx + 1, mid + 1, r, pos, val, seg);
    seg[idx] = seg[2 * idx] + seg[2 * idx + 1];
}

int query(int idx, int l, int r, int s, int e, int seg[8 * MAXX]) {
    if(l > e || r < s)
        return 0;
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return query(2 * idx, l, mid, s, e, seg) + query(2 * idx + 1, mid + 1, r, s, e, seg);
}

bool cmp(C x, C y) {
    return x.s + x.t > y.s + y.t;
}

bool cmp2(Q x, Q y) {
    return x.x > y.x;
}

bool cmp3(C a, C b) {
    return a.ns > b.ns;
}

void solve() {
    sort(tsinh + 1, tsinh + n + 1, cmp);
    for(int i = 1; i <= q; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        if(x + y >= z) {
            // roi vao type 1
            int v1 = lower_bound(norms.begin(), norms.end(), x) - norms.begin() + 1;
            int v2 = lower_bound(normt.begin(), normt.end(), y) - normt.begin() + 1;
            queries[0].push_back({1, v1, v2, 1, i});
        } else {
            // dem so thang S[i] + T[i] >= z
            int l = 1, r = n, _ans = 0;
            while(l <= r) {
                int mid = (l + r) >> 1;
                if(tsinh[mid].s + tsinh[mid].t >= z)
                    _ans = mid, l = mid + 1;
                else
                    r = mid - 1;
            }
            int vd = lower_bound(normd.begin(), normd.end(), z) - normd.begin() + 1;
            int v1 = lower_bound(norms.begin(), norms.end(), x) - norms.begin() + 1;
            int v2 = lower_bound(normt.begin(), normt.end(), y) - normt.begin() + 1;
            ans[i] = _ans;
            queries[1].push_back({1, vd, v1, -1, i});
            queries[1].push_back({2, vd, v2, -1, i});
        }
    }
    int mxs = norms.size(), mxt = normt.size(), mxd = normd.size();
    // xu ly dau tien
    sort(tsinh + 1, tsinh + n + 1, cmp3);
    sort(queries[0].begin(), queries[0].end(), cmp2);
    memset(seg, 0, sizeof(seg));
    int l = 1;
    for(auto r : queries[0]) {
        while(l <= n && tsinh[l].ns >= r.x) {
            update(1, 1, mxt, tsinh[l].nt, 1, seg);
            l++;
        }
        ans[r.idx] += r.del * query(1, 1, mxt, r.y, mxt, seg);
    }
    sort(tsinh + 1, tsinh + n + 1, cmp);
    sort(queries[1].begin(), queries[1].end(), cmp2);
    // type 1 trong queries[1]
    memset(seg, 0, sizeof(seg));
    l = 1;
    for(auto r : queries[1]) {
        if(r.type != 1) continue;
        while(l <= n && tsinh[l].nd >= r.x) {
            update(1, 1, mxd, tsinh[l].ns, 1, seg);
            l++;
        }
        ans[r.idx] += r.del * query(1, 1, mxd, 1, r.y - 1, seg);
    }
    memset(seg, 0, sizeof(seg));
    l = 1;
    for(auto r : queries[1]) {
        if(r.type != 2) continue;
        while(l <= n && tsinh[l].nd >= r.x) {
            update(1, 1, mxt, tsinh[l].nt, 1, seg);
            l++;
        }
        ans[r.idx] += r.del * query(1, 1, mxt, 1, r.y - 1, seg);
    }
    for(int i = 1; i <= q; i++)
        cout << ans[i] << '\n';
}

void normalize() {
    for(int i = 1; i <= n; i++) {
        norms.push_back(tsinh[i].s);
        normt.push_back(tsinh[i].t);
        normd.push_back(tsinh[i].d);
    }
    sort(norms.begin(), norms.end());
    sort(normt.begin(), normt.end());
    sort(normd.begin(), normd.end());
    norms.erase(unique(norms.begin(), norms.end()), norms.end());
    normt.erase(unique(normt.begin(), normt.end()), normt.end());
    normd.erase(unique(normd.begin(), normd.end()), normd.end());
    for(int i = 1; i <= n; i++) {
        tsinh[i].ns = lower_bound(norms.begin(), norms.end(), tsinh[i].s) - norms.begin() + 1;
        tsinh[i].nt = lower_bound(normt.begin(), normt.end(), tsinh[i].t) - normt.begin() + 1;
        tsinh[i].nd = lower_bound(normd.begin(), normd.end(), tsinh[i].d) - normd.begin() + 1;
    }
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++)
        cin >> tsinh[i].s >> tsinh[i].t, tsinh[i].d = tsinh[i].s + tsinh[i].t;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    normalize();
    solve();
}