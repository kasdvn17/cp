#include <bits/stdc++.h>
#define int long long
#define MAXX 700005
using namespace std;

int n, m, q;
int a[MAXX], len[MAXX], heavy[MAXX], offset[MAXX];
int sp[24][MAXX], nxt[24][MAXX];
int L[MAXX], R[MAXX];
pair<int, int> joins[MAXX], queries[MAXX];
// day thu x - phan tu thu y

void solve() {
    // tinh tong cac shift
    for(int i = 1; i <= n + m; i++) {
        sp[0][i] = offset[i];
        nxt[0][i] = heavy[i];
    }
    for(int lg = 1; lg < 22; lg++)
        for(int i = 1; i <= n + m; i++) {
            nxt[lg][i] = nxt[lg - 1][nxt[lg - 1][i]];
            sp[lg][i] = sp[lg - 1][i] + sp[lg - 1][nxt[lg - 1][i]];
        }
    for(int i = 1; i <= q; i++) {
        int dinh = queries[i].first, idx = queries[i].second;
        while(dinh > n) {
            if(L[dinh] <= idx && idx <= R[dinh]) {
                // idx la heavy
                for(int lg = 21; lg >= 0; lg--) {
                    int nw = nxt[lg][dinh];
                    if(nw == 0)
                        continue;
                    int smm = sp[lg][dinh];
                    int nwidx = idx - smm;
                    if(nwidx < 1 || nwidx > len[nw])
                        continue;
                    idx = nwidx;
                    dinh = nw;
                }
            } else {
                if(L[dinh] == 1) {
                    // ben trai la heavy
                    idx -= len[joins[dinh].first];
                    dinh = joins[dinh].second;
                } else {
                    // ben phai la heavy
                    dinh = joins[dinh].first;
                }
            }
        }
        cout << a[dinh] << "\n";
    }
}

void read() {
    cin >> n >> m >> q;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        len[i] = 1;
    }
    for(int i = n + 1; i <= n + m; i++) {
        cin >> joins[i].first >> joins[i].second;
        len[i] = len[joins[i].first] + len[joins[i].second];
        // cout << i << " " << len[i] << " LENGTH\n";
        if(len[joins[i].first] < len[joins[i].second]) {
            heavy[i] = joins[i].second;
            offset[i] = len[joins[i].first];
            L[i] = len[joins[i].first] + 1;
            R[i] = len[i];
        } else {
            heavy[i] = joins[i].first;
            L[i] = 1;
            R[i] = len[joins[i].first];
        }
    }
    for(int i = 1; i <= q; i++)
        cin >> queries[i].first >> queries[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}