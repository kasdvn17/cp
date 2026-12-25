#include <bits/stdc++.h>
#define int long long
#define MAXX 400005
using namespace std;

int n, m, b[MAXX], g[MAXX];
int ghep[MAXX];

namespace sub12 {
    vector<int> ans;

    bool check() {
        return n <= 10;
    }

    void solve() {
        for(int i = 1; i <= n; i++)
            ghep[i] = i, ans.push_back(0);
        do {
            vector<int> cur;
            for(int i = 1; i <= n; i++)
                cur.push_back((b[i] + g[ghep[i]]) % m);
            sort(cur.begin(), cur.end(), greater<int>());
            ans = max(ans, cur);
        } while(next_permutation(ghep + 1, ghep + n + 1));
        for(auto x : ans)
            cout << x << " ";
    }
}

namespace sub34 {
    bool rmb[MAXX], rmg[MAXX];

    bool check() {
        return n <= 100;
    }

    void solve() {
        for(int _ = 1; _ <= n; _++) {
            tuple<int, int, int> mx = {0, 0, 0};
            for(int i = 1; i <= n; i++)
                if(!rmb[i])
                    for(int j = 1; j <= n; j++)
                        if(!rmg[j])
                            mx = max(mx, {(b[i] + g[j]) % m, i, j});
            int tot = get<0>(mx), _i = get<1>(mx), _j = get<2>(mx);
            cout << tot << " ";
            rmb[_i] = rmg[_j] = true;
        }
    }
}

namespace sub5 {
    int cntb[5], cntg[5];

    bool check() {
        return m <= 4;
    }

    void solve() {
        for(int i = 1; i <= n; i++)
            cntb[b[i]]++;
        for(int i = 1; i <= n; i++)
            cntg[g[i]]++;
        if(m == 1) {
            for(int i = 1; i <= n; i++)
                cout << 0 << " ";
            return;
        }
        if(m == 2) {
            int sl = min(cntb[0], cntg[1]) + min(cntb[1], cntg[0]);
            for(int i = 1; i <= sl; i++)
                cout << 1 << " ";
            for(int i = sl + 1; i <= n; i++)
                cout << 0 << " ";
            return;
        }
        if(m == 3) {
            // --
            int sl21 = min(cntb[0], cntg[2]);
            int sl22 = min(cntb[2], cntg[0]);
            int sl23 = min(cntb[1], cntg[1]);

            cntb[0] -= sl21, cntg[2] -= sl21;
            cntb[1] -= sl23, cntg[1] -= sl23;
            cntb[2] -= sl22, cntg[0] -= sl22;

            int sl2 = sl21 + sl22 + sl23;
            // --
            int sl11 = min(cntb[0], cntg[1]);
            int sl12 = min(cntg[0], cntb[1]);
            int sl13 = min(cntb[2], cntg[2]);

            cntb[0] -= sl11, cntg[1] -= sl11;
            cntg[0] -= sl12, cntb[1] -= sl12;
            cntb[2] -= sl13, cntg[2] -= sl13;
            
            int sl1 = sl11 + sl12 + sl13;
            // --
            for(int i = 1; i <= sl2; i++)
                cout << 2 << " ";
            for(int i = 1; i <= sl1; i++)
                cout << 1 << " ";
            for(int i = sl1 + sl2 + 1; i <= n; i++)
                cout << 0 << " ";
            return;
        }
        if(m == 4) {
            // --
            int sl31 = min(cntb[3], cntg[0]);
            int sl32 = min(cntb[0], cntg[3]);
            int sl33 = min(cntb[1], cntg[2]);
            int sl34 = min(cntb[2], cntg[1]);

            cntb[3] -= sl31, cntg[0] -= sl31;
            cntb[0] -= sl32, cntg[3] -= sl32;
            cntb[1] -= sl33, cntg[2] -= sl33;
            cntb[2] -= sl34, cntg[1] -= sl34;

            int sl3 = sl31 + sl32 + sl33 + sl34;
            // --
            int sl21 = min(cntb[3], cntg[3]);
            int sl22 = min(cntb[2], cntg[0]);
            int sl23 = min(cntb[0], cntg[2]);
            int sl24 = min(cntb[1], cntg[1]);

            cntb[3] -= sl21, cntg[3] -= sl21;
            cntb[2] -= sl22, cntg[0] -= sl22;
            cntb[0] -= sl23, cntg[2] -= sl23;
            cntb[1] -= sl24, cntg[1] -= sl24;

            int sl2 = sl21 + sl22 + sl23 + sl24;
            // --
            int sl11 = min(cntb[0], cntg[1]);
            int sl12 = min(cntg[0], cntb[1]);
            int sl13 = min(cntb[2], cntg[3]);
            int sl14 = min(cntg[2], cntb[3]);

            cntb[0] -= sl11, cntg[1] -= sl11;
            cntg[0] -= sl12, cntb[1] -= sl12;
            cntb[2] -= sl13, cntg[3] -= sl13;
            cntg[2] -= sl14, cntb[3] -= sl14;

            int sl1 = sl11 + sl12 + sl13 + sl14;
            // --
            for(int i = 1; i <= sl3; i++)
                cout << 3 << " ";
            for(int i = 1; i <= sl2; i++)
                cout << 2 << " ";
            for(int i = 1; i <= sl1; i++)
                cout << 1 << " ";
            for(int i = sl1 + sl2 + sl3 + 1; i <= n; i++)
                cout << 0 << " ";
        }
    }
}

void solve() {
    if(sub12::check())
        sub12::solve();
    else if(sub5::check())
        sub5::solve();
    else if(sub34::check())
        sub34::solve();
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> b[i];
    for(int i = 1; i <= n; i++)
        cin >> g[i];
}

void file() {
    if(fopen("GSTHEMAN.INP", "r")) {
        freopen("GSTHEMAN.INP", "r", stdin);
        freopen("GSTHEMAN.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}