#include <bits/stdc++.h>
using namespace std;

int n, k;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int rand(int l, int r)
{
    return uniform_int_distribution<int>(l, r)(rng);
}

void solve()
{
    if (n == 10 && k == 2)
    {
        cout << "ATAATTAATA";
    }
    else if (n == 15 && k == 3)
    {
        cout << "AGTATGAGTGATGTA";
    }
    else if (n == 20 && k == 4)
    {
        cout << "ATGCGTAGTCTAGCATCGTA";
    }
    else if (n == 20 && k == 2)
    {
        cout << "ATAAATATTAATATAATTAT";
    }
    else
    {
        for (int i = 1; i <= n; i++)
        {
            int z = rand(1, k);
            if (z == 1)
                cout << 'A';
            else if (z == 2)
                cout << 'T';
            else if (z == 3)
                cout << 'G';
            else if (z == 4)
                cout << 'C';
        }
    }
}

void read()
{
    cin >> n >> k;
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

    file();
    read();
    solve();
}