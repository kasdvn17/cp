#include <bits/stdc++.h>
using namespace std;

int n, k, res;
char s[30];

void bt()
{
}

void solve()
{
    for (int len = 2; len <= n; len += 2)
    {
        for (int i = 1; i + len - 1 <= n; i++)
        {
            int j = i + len - 1;
            int mid = (i + j) / 2;
            string str1 = "", str2 = "";
            for (int k = i; k <= mid; k++)
                str1 += s[k];
            for (int k = mid + 1; k <= j; k++)
                str2 += s[k];
            if (str1 == str2)
                res++;
        }
    }
    cout << res;
}

void read()
{
    string str;
    cin >> str;
    n = str.length();
    for (int i = 1; i <= n; i++)
        s[i] = str[i - 1];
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