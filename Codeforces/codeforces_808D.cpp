#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

int n, a[MAXX];
int pf[MAXX];
vector<pair<int, int>> vals;

void solve() {
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] + a[i], vals.push_back({a[i], i});
    sort(vals.begin(), vals.end());
    for(int i = 0; i <= n; i++) {
        int lft = pf[i], rig = pf[n] - pf[i];
        int diff = abs(rig - lft);
        if(diff & 1)
            continue;
        int tar = diff / 2;
        if(lft < rig) {
            auto it = upper_bound(vals.begin(), vals.end(), make_pair(tar + 1, 0ll));
            if(it == vals.begin())
                continue;
            it--;
            if(it->first != tar || it->second <= i)
                continue;
            cout << "YES";
            return;
        } else {
            auto it = lower_bound(vals.begin(), vals.end(), make_pair(tar, 0ll));
            if(it == vals.end())
                continue;
            if(it->first != tar || it->second > i)
                continue;
            cout << "YES";
            return;
        }
    }
    cout << "NO";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}