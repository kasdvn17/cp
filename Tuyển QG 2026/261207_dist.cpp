#include <bits/stdc++.h>
#define BSIZE 550
#define MAXX 300005
#define INF 1000000000
using namespace std;

struct Node {
	int mx, mn;
	int lmx, lmn, rmx, rmn;
	int ans;
};

int n, q, a[MAXX];
Node seg[4 * MAXX];

Node merge(Node x, Node y) {
	Node res;
	if(x.ans == INF) return y;
	if(y.ans == INF) return x;
	
	res.mx = max(x.mx, y.mx);
	res.mn = min(x.mn, y.mn);
	
	if(x.mx >= y.mx) res.lmx = x.lmx;
	else res.lmx = y.lmx;
	
	if(x.mn <= y.mn) res.lmn = x.lmn;
	else res.lmn = y.lmn;
	
	if(y.mx >= x.mx) res.rmx = y.rmx;
	else res.rmx = x.rmx;
	
	if(y.mn <= x.mn) res.rmn = y.rmn;
	else res.rmn = x.rmn;
	
	res.ans = 1e9;

	if(x.mx > y.mx) {
		if(x.mn < y.mn) res.ans = x.ans;
		else if(x.mn == y.mn) res.ans = min(x.ans, y.lmn - x.rmx + 1);
		else if(x.mn > y.mn)
			res.ans = y.lmn - x.rmx + 1;
	} else if(x.mx == y.mx) {
		if(x.mn < y.mn) res.ans = min(x.ans, y.lmx - x.rmn + 1);
		else if(x.mn == y.mn) res.ans = min({x.ans, y.ans, y.lmn - x.rmx + 1, y.lmx - x.rmn + 1});
		else if(x.mn > y.mn) res.ans = min(y.ans, y.lmn - x.rmx + 1);
	} else if(y.mx > x.mx) {
		if(y.mn < x.mn) res.ans = y.ans;
		else if(y.mn == x.mn) res.ans = min(y.ans, y.lmx - x.rmn + 1);
		else if(y.mn > x.mn)
			res.ans = y.lmx - x.rmn + 1;
	}
	
	return res;
}

void build(int idx, int l, int r) {
	if(l == r) {
		seg[idx] = {a[l], a[l], l, l, l, l, 1};
		return;
	}
	int mid = (l + r) >> 1;
	build(2 * idx, l, mid);
	build(2 * idx + 1, mid + 1, r);
	seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int s, int e) {
	if(l > e || r < s)
		return {-INF, INF, 1, 1, INF, INF, INF};
	if(l >= s && r <= e)
		return seg[idx];
	int mid = (l + r) >> 1;
	return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
	build(1, 1, n);
	for(int i = 1; i <= q; i++) {
		int l, r;
		cin >> l >> r;
		Node vv = query(1, 1, n, l, r);
		cout << vv.ans << "\n";
	}
}

void read() {
	cin >> n >> q;
	for(int i = 1; i <= n; i++)
		cin >> a[i];
}

void file() {
	if(fopen("DIST.INP", "r")) {
		freopen("DIST.INP", "r", stdin);
		freopen("DIST.OUT", "w", stdout);
	}
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	file();
	read();
	solve();
}
