#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
#define MOD 1000000007
#define INF 1000000000000000000
using namespace std;

struct Node {
    int val, cnt;
};

Node merge(Node x, Node y) {
    Node res;
    if(x.val == y.val) return {x.val, (x.cnt + y.cnt) % MOD};
    else if(x.val < y.val) return {x.val, x.cnt};
    else return {y.val, y.cnt};
}

int n, L, R, a[MAXX], lazy[4 * MAXX];
int dp[MAXX];
Node seg[4 * MAXX];
stack<int> stmx, stmn;

void fix(int idx, int l, int r) {
    if(!lazy[idx])
        return;
    seg[idx].val += lazy[idx];
    if(l != r) {
        lazy[2 * idx] += lazy[idx];
        lazy[2 * idx + 1] += lazy[idx];
    }
    lazy[idx] = 0;
}

void build(int idx, int l, int r) {
    seg[idx] = {INF, 0};
    if(l == r)
        return;
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
}

void update(int idx, int l, int r, int s, int e, int val) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazy[idx] += val;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, s, e, val);
    update(2 * idx + 1, mid + 1, r, s, e, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void assign(int idx, int l, int r, int pos, int val, int ways) {
    fix(idx, l, r);
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx] = {val, ways};
        return;
    }
    int mid = (l + r) >> 1;
    assign(2 * idx, l, mid, pos, val, ways);
    assign(2 * idx + 1, mid + 1, r, pos, val, ways);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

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
    // f(j) = max(p[j => i]) - min(p[j => i]) + j
    // f(j) >= i va dau = xay ra thi do la doan tot
    // thi dem tong cac cach chon ra f(j) min
    dp[0] = 1;
    for(int i = 1; i <= n; i++) {
        assign(1, 1, n, i, i, dp[i - 1]);
        while(stmx.size() && a[i] > a[stmx.top()]) {
            int curpos = stmx.top();
            stmx.pop();
            int lft = stmx.size() ? stmx.top() + 1 : 1;
            update(1, 1, n, lft, curpos, a[i] - a[curpos]);
        }
        stmx.push(i);
        while(stmn.size() && a[i] < a[stmn.top()]) {
            int curpos = stmn.top();
            stmn.pop();
            int lft = stmn.size() ? stmn.top() + 1 : 1;
            update(1, 1, n, lft, curpos, a[curpos] - a[i]);
        }
        stmn.push(i);
        // L <= i - j + 1 <= R
        // L - i - 1 <= -j <= R - i - 1
        // i - L + 1 >= j >= i - R + 1
        int lft = i - R + 1, rig = i - L + 1;
        if(rig < 1)
            continue;
        // cout << i << " " << lft << " " << rig << "\n";
        lft = max(lft, 1ll);
        Node qrmn = query(1, 1, n, lft, rig);
        if(qrmn.val == i) {
            dp[i] = qrmn.cnt;
        }
    }
    cout << dp[n];
}

void read() {
    cin >> n >> L >> R;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}