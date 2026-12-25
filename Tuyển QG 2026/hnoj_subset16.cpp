#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, l, r, a[MAXX];

namespace sub12 {
    vector<pair<int, int>> lef, rig;

    void bt(int idx, int end, int sm, int mask, vector<pair<int, int>>& vec) {
        if(idx == end + 1) {
            vec.push_back({sm, mask});
            return;
        }
        bt(idx + 1, end, sm, mask, vec);
        bt(idx + 1, end, sm + a[idx], mask | (1ll << idx), vec);
    }

    bool check() {
        return n <= 40;
    }

    void solve() {
        queue<int> q;
        bt(1, n / 2, 0, 0, lef);
        bt(n / 2 + 1, n, 0, 0, rig);
        sort(lef.begin(), lef.end());
        sort(rig.begin(), rig.end());
        for(auto [cl, msk] : lef) {
            // l <= cl + cr <= r
            // l - cl <= cr <= r - cl
            auto lo = lower_bound(rig.begin(), rig.end(), make_pair(l - cl, 0ll));
            if(lo == rig.end())
                continue;
            int sm = cl + lo->first;
            if(sm > r)
                continue;
            int nmask = lo->second | msk;
            for(int i = 1; i <= n; i++)
                if(nmask >> i & 1)
                    q.push(i);
            cout << q.size() << "\n";
            while(q.size())
                cout << q.front() << " ", q.pop();
            return;
        }
    }
}

namespace sub3 {
    bool dp[82][100005], trace[82][100005];

    bool check() {
        return n <= 80 && l <= 100000 && r <= 100000;
    }

    void solve() {
        dp[0][0] = true;
        for(int i = 1; i <= n; i++)
            for(int w = 0; w <= 100000; w++) {
                dp[i][w] = dp[i - 1][w];
                if(dp[i][w])
                    continue;
                if(w >= a[i] && dp[i - 1][w - a[i]]) {
                    dp[i][w] = true;
                    trace[i][w] = true;
                }
            }
        int chosen = 0;
        for(int i = l; i <= r; i++)
            if(dp[n][i]) {
                chosen = i;
                break;
            }
        stack<int> ans;
        for(int i = n; i >= 1; i--) {
            if(trace[i][chosen]) ans.push(i), chosen -= a[i];
        }
        cout << ans.size() << "\n";
        while(ans.size())
            cout << ans.top() << " ", ans.pop();
    }
}

namespace sub5 {
    bool check() {
        for(int i = 1; i <= n; i++)
            if(a[i] != i)
                return false;
        return true;
    }

    void solve() {
        int cur = 0;
        for(int i = 1; i <= n; i++) {
            cur += i;
            if(cur < l)
                continue;
            int diff = cur - l;
            queue<int> q;
            for(int j = 1; j <= i; j++) {
                if(cur > r && j == diff) continue;
                q.push(j);
            }
            cout << q.size() << "\n";
            while(q.size())
                cout << q.front() << " ", q.pop();
            return;
        }
    }
}

namespace osub {
    int pf[MAXX];
    pair<int, int> c[MAXX];

    void solve() {
        for(int i = 1; i <= n; i++)
            c[i] = {a[i], i};
        sort(c + 1, c + n + 1);
        for(int i = 1; i <= n; i++)
            pf[i] = pf[i - 1] + c[i].first;
        for(int sz = 1; sz <= n; sz++) {
            int lf = pf[sz];
            int rig = pf[n] - pf[n - sz];
            if(lf > r || rig < l)
                continue;
            for(int i = sz; i <= n; i++) {
                int sm = pf[i] - pf[i - sz];
                if(sm < l || sm > r)
                    continue;
                cout << sz << "\n";
                vector<int> res;
                for(int j = i - sz + 1; j <= i; j++)
                    res.push_back(c[j].second);
                sort(res.begin(), res.end());
                for(auto v : res)
                    cout << v << " ";
                return;
            }
        }
    }
}

void solve() {
    if(sub12::check()) sub12::solve();
    else if(sub3::check()) sub3::solve();
    else if(sub5::check()) sub5::solve();
    else osub::solve();
}

void read() {
    cin >> n >> l >> r;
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