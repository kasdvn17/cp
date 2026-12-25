#include <bits/stdc++.h>
#define MAXX 200005
#define MAXS2 1002
using namespace std;

struct Q {
    string type;
    int i;
    char c, d;
};

int n, q, lenP, a[MAXX], pos[26];
char P[30];
Q queries[MAXX];
string S[MAXX], T[MAXX];

namespace sub1 {
    bool check() {
        if(n > 100 || q > 100)
            return false;
        for(int i = 1; i <= n; i++)
            if((int)T[i].length() > 10)
                return false;
        return true;
    }

    void solve() {
        S[0] = "";
        for(int i = 1; i <= n; i++)
            S[i] = S[a[i]] + T[i];
        for(int i = 1; i <= lenP; i++)
            pos[P[i] - 'a'] = i;
        for(int i = 1; i <= q; i++) {
            if(queries[i].type == "SWAP") swap(pos[queries[i].c - 'a'], pos[queries[i].d - 'a']);
            else {
                // RANK i
                int idx = queries[i].i;
                int cnt = 0;
                for(int j = 1; j <= n; j++)
                    if(j != idx) {
                        int l = 1, r = 1, found = 0;
                        while(l <= S[j].length() && r <= S[idx].length()) {
                            char x = S[j][l - 1], y = S[idx][r - 1];
                            if(pos[x - 'a'] < pos[y - 'a']) {
                                // S[i] < S[idx]
                                cnt++;
                                found = 1;
                                break;
                            } else if(pos[x - 'a'] > pos[y - 'a']) {
                                found = 1;
                                break;
                            }
                            l++, r++;
                        }
                        if(!found && S[j].length() < S[idx].length()) cnt++;
                    }
                cout << cnt << "\n";
            }
        }
    }
};

namespace sub2 {
    const int MOD = 1000000007;
    const int BASE = 31;
    const int MX2 = 1000002;

    vector<int> hash[MAXS2];

    bool check() {
        if(n > 1000 || q > 1000)
            return false;
        for(int i = 1; i <= n; i++)
            if(a[i] != 0)
                return false;
        return true;
    }

    void solve() {
        for(int i = 1; i <= lenP; i++)
            pos[P[i] - 'a'] = i;
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= T[i].length(); j++) {
                int prevhash = (hash[i].size() ? hash[i].back() : 0);
                int v = ((prevhash * BASE) % MOD + T[i][j - 1] - 'a' + 1) % MOD;
                hash[i].push_back(v);
            }
        }
        for(int iq = 1; iq <= q; iq++) {
            if(queries[iq].type == "SWAP") swap(pos[queries[iq].c - 'a'], pos[queries[iq].d - 'a']);
            else {
                // RANK i
                int idx = queries[iq].i;
                int cnt = 0;
                for(int j = 1; j <= n; j++)
                    if(j != idx) {
                        // tim vi tri cuoi cung giong nhau
                        int lo = 1, hi = min(T[idx].length(), T[j].length()), ans = 0;
                        while(lo <= hi) {
                            int mid = (lo + hi) >> 1;
                            int v1 = hash[j][mid - 1], v2 = hash[idx][mid - 1];
                            if(v1 == v2) ans = mid, lo = mid + 1;
                            else hi = mid - 1;
                        }
                        if(ans == min(T[idx].length(), T[j].length())) {
                            if(T[j].length() < T[idx].length()) cnt++;
                        } else {
                            char v1 = T[j][ans], v2 = T[idx][ans];
                            int vv1 = pos[v1 - 'a'], vv2 = pos[v2 - 'a'];
                            if(vv1 < vv2) cnt++;
                        }
                    }
                cout << cnt << "\n";
            }
        }
    }
}
namespace sub4 {
    int end_le[1000005], end_chan[1000005], len[MAXX];

    bool check() {
        for (int i = 1; i <= n; i++)
            if (a[i] != max(0, i - 2)) return false;
        return true;
    }

    void solve() {
        for (int i = 1; i <= lenP; i++) pos[P[i] - 'a'] = i;
        string le = "", chan = "";
        for (int i = 1; i <= n; i++) {
            if (i & 1) {
                le += T[i];
                len[i] = le.length();
                end_le[len[i]] = (i + 1) / 2;
            } else {
                chan += T[i];
                len[i] = chan.length();
                end_chan[len[i]] = i / 2;
            }
        }
        int max_l = max(le.length(), chan.length());
        for (int i = 1; i <= max_l; i++) {
            if (!end_le[i]) end_le[i] = end_le[i - 1];
            if (!end_chan[i]) end_chan[i] = end_chan[i - 1];
        }
        int idxkhac = 0;
        while (idxkhac < min(le.length(), chan.length()) && le[idxkhac] == chan[idxkhac]) idxkhac++;
        for (int iq = 1; iq <= q; iq++) {
            if (queries[iq].type == "SWAP") swap(pos[queries[iq].c - 'a'], pos[queries[iq].d - 'a']);
            else {
                int idx = queries[iq].i, res = (idx - 1) / 2, L = len[idx];
                if (idx & 1) {
                    if (L <= idxkhac) res += end_chan[L - 1];
                    else {
                        res += end_chan[idxkhac];
                        if (idxkhac < chan.length() && pos[chan[idxkhac] - 'a'] < pos[le[idxkhac] - 'a'])
                            res += (n / 2) - end_chan[idxkhac];
                    }
                } else {
                    if (L <= idxkhac) res += end_le[L - 1];
                    else {
                        res += end_le[idxkhac];
                        if (idxkhac < le.length() && pos[le[idxkhac] - 'a'] < pos[chan[idxkhac] - 'a'])
                            res += ((n + 1) / 2) - end_le[idxkhac];
                    }
                }
                cout << res << "\n";
            }
        }
    }
}

void solve() {
    if(sub1::check())
        sub1::solve();
    else if(sub2::check())
        sub2::solve();
    else if(sub4::check())
        sub4::solve();
    else sub1::solve();
}

void read() {
    cin >> n >> q;
    string str;
    cin >> str;
    lenP = str.length();
    for(int i = 1; i <= lenP; i++)
        P[i] = str[i - 1];
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i <= n; i++)
        cin >> T[i];
    for(int i = 1; i <= q; i++) {
        cin >> queries[i].type;
        if(queries[i].type == "RANK") cin >> queries[i].i;
        else cin >> queries[i].c >> queries[i].d;
    }
}

void file() {
    if(fopen("DISORDER.INP", "r")) {
        freopen("DISORDER.INP", "r", stdin);
        freopen("DISORDER.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}