#include <bits/stdc++.h>
#define MAXX 2002
#define MAX2 1000005
#define MAX3 800
using namespace std;

int n, h[MAXX], dp[MAXX][4];
int seg[4][4 * MAX2], cdp[MAX3][4];
int res, mxval;
vector<int> hvi[MAXX];
// 0: len - 1: xuong - 2: len - 3: xuong
// luu gia tri vao segtree

namespace sub12 {
	bool check() {
		for(int i = 1; i <= n; i++)
			if(h[i] >= 1e6) return false;
		return true;
	}
	
	void update(int idx, int l, int r, int pos, int val, int seg[4 * MAX2]) {
		if(l > pos || r < pos)
			return;
		if(l == r) {
			seg[idx] = max(seg[idx], val);
			return;
		}
		int mid = (l + r) >> 1;
		update(2 * idx, l, mid, pos, val, seg);
		update(2 * idx + 1, mid + 1, r, pos, val, seg);
		seg[idx] = max(seg[2 * idx], seg[2 * idx + 1]);
	}
	
	int query(int idx, int l, int r, int s, int e, int seg[4 * MAX2]) {
		if(l > e || r < s)
			return 0;
		if(l >= s && r <= e)
			return seg[idx];
		int mid = (l + r) >> 1;
		return max(query(2 * idx, l, mid, s, e, seg), query(2 * idx + 1, mid + 1, r, s, e, seg));
	}
	
	void solve() {
		for(int i = 1; i <= n; i++) {
			// tinh tat ca hoan vi
			string tmp = to_string(h[i]);
			sort(tmp.begin(), tmp.end());
			do {
				hvi[i].push_back(stoll(tmp));
				mxval = max(mxval, hvi[i].back());
			} while(next_permutation(tmp.begin(), tmp.end()));
			sort(hvi[i].begin(), hvi[i].end());
			hvi[i].erase(unique(hvi[i].begin(), hvi[i].end()), hvi[i].end());
		}
		for(int i = 1; i <= n; i++) {
			// query
			for(int j = 0; j < (int)hvi[i].size(); j++) {
				int val = hvi[i][j];
				// check len 1st
				int z0 = query(1, 0, mxval, 0, val - 1, seg[0]) + 1;
				cdp[j][0] = z0;
				// check xuong 1st
				int z1 = max(query(1, 0, mxval, val + 1, mxval, seg[1]), query(1, 0, mxval, val + 1, mxval, seg[0])) + 1;
				cdp[j][1] = z1;
				// check len 2nd
				int z2 = max(query(1, 0, mxval, 0, val - 1, seg[2]), query(1, 0, mxval, 0, val - 1, seg[1])) + 1;
				cdp[j][2] = z2;
				// check xuong 2nd
				int z3 = max(query(1, 0, mxval, val + 1, mxval, seg[3]), query(1, 0, mxval, val + 1, mxval, seg[2])) + 1;
				cdp[j][3] = z3;
			}
			// update
			for(int j = 0; j < (int)hvi[i].size(); j++) {
				int val = hvi[i][j];
				int z0 = cdp[j][0], z1 = cdp[j][1], z2 = cdp[j][2], z3 = cdp[j][3];
				update(1, 0, mxval, val, z0, seg[0]);
				update(1, 0, mxval, val, z1, seg[1]);
				update(1, 0, mxval, val, z2, seg[2]);
				update(1, 0, mxval, val, z3, seg[3]);
				res = max(res, z3);
			}
		}
		cout << res;
	}
}

void solve() {
	sub12::solve();
}

void read() {
	cin >> n;
	for(int i = 1; i <= n; i++)
		cin >> h[i];
}

void file() {
	if(fopen("CHUM.INP", "r")) {
		freopen("CHUM.INP", "r", stdin);
		freopen("CHUM.OUT", "w", stdout);
	}
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	file();
	read();
	solve();
}
