#include <bits/stdc++.h>
#define MAXX 300005
using namespace std;

int n, a[MAXX];
deque<int> pos[MAXX];
set<pair<int, int>> oke;
set<pair<int, int>> curhave;
vector<int> res;

void solve() {
    for(int i = 1; i <= n; i++)
        if(pos[i].size()) {
            curhave.insert({pos[i].front(), i});
            oke.insert({pos[i].size(), i});
        }
    if(oke.rbegin()->first > (int)((n + 1) / 2)) {
        cout << -1;
        return;
    }
    for(int i = 1; i <= n; i++) {
        int posnn = curhave.begin()->first;
        auto [slmx, gtmx] = *oke.rbegin();
        // cout << "--\n";
        // for(auto x : curhave)
            // cout << x.first << " " << x.second << "\n";
        // cout << "--\n";
        // cout << "check: " << i << " " << posnn << "\n";
        // cout << slmx << " " << gtmx << " " << n - i + 1 << " mx\n";
        if(slmx > (int)((n - i + 1) / 2)) {
            // cout << "forced\n";
            // buoc phai lay mx
            res.push_back(pos[gtmx].front());
            oke.erase({pos[gtmx].size(), gtmx});
            curhave.erase({pos[gtmx].front(), gtmx});
            pos[gtmx].pop_front();
            if(pos[gtmx].size()) {
                oke.insert({pos[gtmx].size(), gtmx});
                curhave.insert({pos[gtmx].front(), gtmx});
            }
            continue;
        }
        int val = a[posnn];
        if(res.size() && val == a[res.back()]) {
            // cout << "bi trung\n";
            // trung nhau
            auto [_, cl] = *next(curhave.begin());
            res.push_back(_);
            oke.erase({pos[cl].size(), cl});
            curhave.erase({_, cl});
            pos[cl].pop_front();
            if(pos[cl].size()) {
                oke.insert({pos[cl].size(), cl});
                curhave.insert({pos[cl].front(), cl});
            }
        } else {
            // cout << "oke\n";
            res.push_back(posnn);
            oke.erase({pos[val].size(), val});
            curhave.erase({posnn, val});
            pos[val].pop_front();
            if(pos[val].size()) {
                oke.insert({pos[val].size(), val});
                curhave.insert({pos[val].front(), val});
            }
        }
    }
    for(auto x : res)
        cout << x << " ";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]].push_back(i);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}