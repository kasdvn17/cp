#include <bits/stdc++.h>
#define int long long
#define MAXX 1000005
#define INF 1000000000000000000
using namespace std;

struct Node {
    int tong, cnt;
};

struct Q {
    int l, r, sign;
};

Node merge(Node x, Node y) {
    //if(x.valmin == y.valmin) return {x.valmin, x.slmin + y.slmin};
    //if(x.valmin < y.valmin) return x;
    //return y;
    return{x.tong + y.tong, x.cnt + y.cnt};
}

int n, res, mxr, mxc, k;
Node seg[4 * MAXX];
vector<Q> queries[MAXX];
/*
void build(int idx, int l, int r) {
    if(l == r) {
        seg[idx] = {0, 1};
        return;
    }
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}
*/
void update(int idx, int l, int r, int s, int e, int val) {
    if(l > e || r < s)
        return;
    if(l == r){
        seg[idx].tong += val;
        if(seg[idx].tong == k){
            seg[idx].cnt = 1;
            cout << "yes" << " ";
        }
        else{
            seg[idx].cnt = 0;
        }
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, s, e, val);
    update(2 * idx + 1, mid + 1, r, s, e, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}
/*
Node query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return {INF, 0};
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    //build(1, 1, mxc);
    // cout << mxc << "\n";
    for(int i = 1; i <= mxr; i++) {
        // cout << "check: " << i << "\n";
        for(auto [l, r, sign] : queries[i])
            update(1, 1, mxc, l, r, sign);//, cout << l << " " << r << " " << sign << "\n";
        Node z = query(1, 1, mxc, 1, mxc);
        // cout << z.valmin << " " << z.slmin << "\n";
        if(z.valmin == 0) res += mxc - z.slmin;
    }
    cout << res;
}
*/
int max_x = 0;
void read() {
    cin >> n >> k;
    for(int i = 1; i <= n; i++) {
        int x, y;
        cin >> x >> y;
        //x++, y++;
        //1, x, 1; 1, y + 1, -1 
        max_x = max(max_x, x);
        queries[1].push_back({1, y, 1});
        queries[x + 1].push_back({1, y, -1});
    }
    int res = 0;
    for(int i = 1; i <= max_x; i++){
        for(auto qu : queries[i]){
            cout << qu.l << " " << qu.r << " " << qu.sign << ": ";
            update(1, 1, max_x, qu.l, qu.r, qu.sign);
            cout << "\n";
        }
        res += seg[1].cnt;
        //cout << res << " ";
    }
    cout << res;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    //solve();
}