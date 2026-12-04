#include <bits/stdc++.h>
using namespace std;

int n, k;
pair<int, string> res = {1e9, "#"};
char s[30];

int cnt(string x)
{
    int n = x.length(), res = 0;
    for (int len = 2; len <= n; len += 2)
    {
        for (int i = 1; i + len - 1 <= n; i++)
        {
            int j = i + len - 1;
            int mid = (i + j) / 2;
            string str1 = "", str2 = "";
            for (int k = i; k <= mid; k++)
                str1 += x[k - 1];
            for (int k = mid + 1; k <= j; k++)
                str2 += x[k - 1];
            if (str1 == str2)
                res++;
        }
    }
    return res;
}

void bt(int idx, string str, int cntt)
{
    if (cntt > 53)
        return;
    if (res.first == 53)
        return;
    if (idx == 100)
    {
        res = min(res, {cnt(str), str});
        return;
    }
    bt(idx + 1, str + 'A', cntt + (str.size() && str.back() == 'A'));
    bt(idx + 1, str + 'T', cntt + (str.size() && str.back() == 'T'));
}

void solve()
{
    bt(0, "", 0);
    cout << res.first << " " << res.second;
}

void read()
{
}

void file()
{
    if (fopen("DNASYNTH.INP", "r"))
    {
        freopen("DNASYNTH.INP", "r", stdin);
        freopen("DNASYNTH.OUT", "w", stdout);
    }
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}