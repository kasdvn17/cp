#include <bits/stdc++.h>
#define ll long long
#define MAXX 502
#define MOD 1022071997
using namespace std;

int n, a[MAXX], rel[MAXX];
int dp[MAXX][MAXX];

namespace sub1 {
	bool check() {
		return n <= 13;
	}
	
	void solve() {
		if (n == 1) {
			cout << 1 << '\n';
			return;
		}
		vector<int> p(n - 1);
		iota(p.begin(), p.end(), 1);
		int ans = 0;
		do {
			vector<int> b(n + 1);
			for (int i = 1; i <= n; i++) b[i] = a[i];
			for (int idx : p) {
				swap(b[idx], b[idx + 1]);
			}
			bool ok = true;
			for (int i = 1; i <= n; i++) {
				if (b[i] != i) {
					ok = false;
					break;
				}
			}
			if (ok) ans++;
		} while (next_permutation(p.begin(), p.end()));
		
		cout << ans % MOD << '\n';
	}
}

void solve() {
	if(sub1::check()) sub1::solve();
	else cout << 0 << '\n';
}

void read() {
	cin >> n;
	for(int i = 1; i <= n; i++)
		cin >> a[i];
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int t;
	cin >> t;
	while(t--) {
		read();
		solve();
	}
}