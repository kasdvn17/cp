#include <bits/stdc++.h>
#define MAXX 500005
using namespace std;

struct Q {
    int type, x, y;
};

int q, c, hang = 1, cot = 1;
int bithang[MAXX], bitcot[MAXX];
pair<int, int> valhang[MAXX], valcot[MAXX];
// time - gia tri
Q queries[MAXX];
stack<int> res;

int query(int idx, int sl, int bit[MAXX]) {
    int res = 0;
    while(idx > 0) {
        res += bit[idx];
        idx -= idx & (-idx);
    }
    return res;
}

void update(int idx, int val, int sl, int bit[MAXX]) {
    while(idx <= sl) {
        bit[idx] += val;
        idx += idx & (-idx);
    }
}

int walk(int tar, int sl, int bit[MAXX]) {
    int idx = 0, mask = 1;
    while(mask <= sl) mask <<= 1;
    mask >>= 1;
    for(int i = mask; i != 0; i >>= 1) {
        if(idx + i <= sl && bit[idx + i] < tar) {
            tar -= bit[idx + i];
            idx += i;
        }
    }
    return idx + 1;
    // int l = 1, r = sl, ans = 0;
    // while(l <= r) {
    //     int mid = (l + r) >> 1;
    //     if(query(mid, sl, bit) >= tar)
    //         ans = mid, r = mid - 1;
    //     else
    //         l = mid + 1;
    // }
    // return ans;
}

void reset(int sl, int bit[MAXX]) {
    for(int i = 1; i <= sl; i++)
        bit[i] = 1;
    for(int i = 1; i <= sl; i++) {
        int par = i + (i & (-i));
        if(par <= sl)
            bit[par] += bit[i];
    }
}

void solve() {
    reset(hang, bithang);
    reset(cot, bitcot);
    for(int i = q; i >= 1; i--) {
        int x = queries[i].x, y = queries[i].y;
        if(queries[i].type == 1) {
            // tim thang bit 1 thu x + 1
            int idx = walk(x + 1, hang, bithang);
            if(idx < 1 || idx > hang)
                continue;
            valhang[idx] = {i, y};
            update(idx, -1, hang, bithang);
        } else if(queries[i].type == 2) {
            int idx = walk(x + 1, cot, bitcot);
            if(idx < 1 || idx > cot)
                continue;
            valcot[idx] = {i, y};
            update(idx, -1, cot, bitcot);
        }
    }
    int vh1 = walk(1, hang, bithang);
    valhang[vh1] = {0, c};
    int vc1 = walk(1, cot, bitcot);
    valcot[vc1] = {0, c};
    // cout << vh1 << " " << vc1 << "\n";
    reset(hang, bithang);
    reset(cot, bitcot);
    for(int i = q; i >= 1; i--) {
        int x = queries[i].x, y = queries[i].y;
        if(queries[i].type == 1) {
            int idx = walk(x + 1, hang, bithang);
            if(idx < 1 || idx > hang)
                continue;
            update(idx, -1, hang, bithang);
        } else if(queries[i].type == 2) {
            int idx = walk(x + 1, cot, bitcot);
            if(idx < 1 || idx > cot)
                continue;
            update(idx, -1, cot, bitcot);
        } else {
            int u = walk(x, hang, bithang);
            int v = walk(y, cot, bitcot);
            pair<int, int> ree = max(valhang[u], valcot[v]);
            res.push(ree.second);
        }
    }
    while(res.size())
        cout << res.top() << "\n", res.pop();
}

void read() {
    cin >> q >> c;
    for(int i = 1; i <= q; i++) {
        cin >> queries[i].type >> queries[i].x >> queries[i].y;
        if(queries[i].type == 1) hang++;
        else if(queries[i].type == 2) cot++;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}