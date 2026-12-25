#include <bits/stdc++.h>
#define int long long
#define MAX1 200005
#define MAX2 1000002
using namespace std;

int n, d, s;
int a[MAX1];
vector<pair<int, int>> ans;
multiset<pair<int, int>> ms;

void solve() {
    for(int i = 1; i <= n; i++)
        ms.insert({a[i], i});
    while(ms.size() > 1) {
        int mn = ms.begin()->first, mx = ms.rbegin()->first;
        int imn = ms.begin()->second, imx = ms.rbegin()->second;
        if(mn + mx == s) {
            ans.push_back({imn, imx});
            ms.erase({mn, imn});
            ms.erase({mx, imx});
        } else if(mn + mx < s) {
            int tar = mn + d;
            ms.erase({mn, imn});
            auto v2 = ms.lower_bound({tar, 0});
            if(v2 != ms.end() && v2->first == tar) {
                ans.push_back({imn, v2->second});
                ms.erase(v2);
            } else {
                cout << -1;
                return;
            }
        } else if(mn + mx > s) {
            int tar = mx - d;
            ms.erase({mx, imx});
            auto v2 = ms.lower_bound({tar, 0});
            if(v2 != ms.end() && v2->first == tar) {
                ans.push_back({imx, v2->second});
                ms.erase(v2);
            } else {
                cout << -1;
                return;
            }
        }
    }
    if(ms.size()) {
        cout << -1;
        return;
    }
    for(auto v : ans)
        cout << v.first << " " << v.second << "\n";
}

void read() {
    cin >> n >> d >> s;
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