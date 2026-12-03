#include <bits/stdc++.h>
#define int long long
#define MAXX 1000002
using namespace std;

int n, k, l, chuhoa, res = 1e9;
int pf[MAXX];
pair<int, int> dp[MAXX]; // tong - so thang da dung
char s[MAXX];

pair<int, int> check(int lambda) {
    // moi lan lat thi - lambda
    // tong cac doan l, r sao cho
    dp[0] = {0, 0};
    for(int i = 1; i <= n; i++) {
        dp[i] = dp[i - 1];
        int z = max(0ll, i - l);
        int tot = pf[i] - pf[z];
        int fir = dp[z].first + tot - lambda, sec = dp[z].second + 1;
        if(dp[i].first < fir || (dp[i].first == fir && dp[i].second > sec))
            dp[i] = {fir, sec};
    }
    return dp[n];
}

// dua tat ca ve chu thuong
void exec() {    
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] + (s[i] >= 'a' && s[i] <= 'z');
    pair<int, int> _chk = check(0);
    if(_chk.second <= k) {
        res = min(res, pf[n] - _chk.first);
        return;
    }
    int l = 0, r = 1e7, ans = -1;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(check(mid).second <= k)
            ans = mid, r = mid - 1;
        else
            l = mid + 1;
    }
    if(ans == -1)
        return;
    pair<int, int> vv = check(ans);
    // cout << vv.first << " " << vv.second << " " << ans << " " << ans * k << "\n";
    res = min(res, pf[n] - (vv.first + ans * k));
}

void solve() {
    int slu = 0, sll = 0;
    for(int i = 1; i <= n; i++) {
        if(s[i] >= 'a' && s[i] <= 'z') sll++;
        else slu++;
    }
    res = min(slu, sll);
    exec();
    for(int i = 1; i <= n; i++) {
        if(s[i] >= 'a' && s[i] <= 'z') s[i] = toupper(s[i]);
        else s[i] = tolower(s[i]);
    }
    exec();
    cout << res;
}

void read() {
    string str;
    cin >> n >> k >> l >> str;
    for(int i = 1; i <= n; i++)
        s[i] = str[i - 1];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}
