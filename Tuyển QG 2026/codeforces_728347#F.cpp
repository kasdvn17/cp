#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, m, k;
int dp[MAXX][26], nxt[MAXX][26], all[MAXX];
int last[26], mxx[26];
bool blocked[27][27];
char s[MAXX];

void reset() {
    memset(dp, 0, sizeof(dp));
    memset(nxt, 0, sizeof(nxt));
    memset(all, 0, sizeof(all));
    memset(blocked, false, sizeof(blocked));
    memset(last, 0, sizeof(last));
    memset(mxx, 0, sizeof(mxx));
}

void solve() {
    for(int i = n; i >= 1; i--) {
        int chc = s[i] - 'a';
        all[i] = 1;
        // for(int j = i + 1; j <= n; j++)
        //     if(!blocked[chc][s[j] - 'a'] && dp[i][s[j] - 'a'] < all[j] + 1) {
        //         dp[i][s[j] - 'a'] = all[j] + 1;
        //         all[i] = max(all[i], dp[i][s[j] - 'a']);
        //         nxt[i][s[j] - 'a'] = j;
        //     }
        for(int ch = 0; ch < 26; ch++) {
            if(blocked[chc][ch])
                continue;
            if(!mxx[ch])
                continue;
            dp[i][ch] = all[mxx[ch]] + 1;
            all[i] = max(all[i], dp[i][ch]);
            nxt[i][ch] = mxx[ch];
        }
        last[chc] = i;
        if(all[mxx[chc]] < all[i])
            mxx[chc] = i;
    }
    char cur = '#';
    int idx = -1;
    for(int ch = 0; ch < 26; ch++) {
        if(all[last[ch]] >= k) {
            cur = char(ch + 'a');
            idx = last[ch];
            break;
        }
    }
    if(cur == '#') {
        cout << "-1\n";
        return;
    }
    while(k > 0) {
        cout << cur;
        for(int ch = 0; ch < 26; ch++) {
            if(dp[idx][ch] >= k) {
                idx = nxt[idx][ch];
                cur = char(ch + 'a');
                break;
            }
        }
        k--;
    }
    cout << "\n";
}

void read() {
    cin >> n >> m >> k;
    string str;
    cin >> str;
    for(int i = 1; i <= n; i++)
        s[i] = str[i - 1];
    for(int i = 1; i <= m; i++) {
        char u, v;
        cin >> u >> v;
        blocked[u - 'a'][v - 'a'] = true;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while(t--) {
        reset();
        read();
        solve();
    }
}