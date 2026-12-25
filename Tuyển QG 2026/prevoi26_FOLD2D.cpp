#include <bits/stdc++.h>
#define MAX123 2048
#define MAXQ 20002
using namespace std;

struct Q
{
    int r1, c1;
    int r2, c2;
};

int R, C, q;
int ans = 1e9;
tuple<int, int, int> invalid = {-1, -1, -1};
Q queries[MAXQ];

int cord(int x, int y)
{
    return x * C + y;
}

tuple<int, int, int> transform(int h, int r, int c, int H, int R, int C, int type)
{
    if (type == 1)
    {
        if (R & 1)
            return invalid;
        if (r < R / 2)
            return {h + H, r, c};
        else
            return {H - 1 - h, R - 1 - r, c};
    }
    else if (type == 2)
    {
        if (R & 1)
            return invalid;
        if (r < R / 2)
            return {h, r, c};
        else
            return {2 * H - 1 - h, R - 1 - r, c};
    }
    else if (type == 3)
    {
        if (C & 1)
            return invalid;
        if (c < C / 2)
            return {h + H, r, c};
        else
            return {H - 1 - h, r, C - 1 - c};
    }
    else if (type == 4)
    {
        if (C & 1)
            return invalid;
        if (c < C / 2)
            return {h, r, c};
        else
            return {2 * H - 1 - h, r, C - 1 - c};
    }
}

void bt(int H, int R, int C, int h1, int r1, int c1, int h2, int r2, int c2)
{
    if (ans == 0)
        return;
    if (r1 == r2 && c1 == c2)
        ans = min(ans, abs(h1 - h2));
    if (R == 0 && C == 0)
    {
        return;
    }
    // gap ngang len tren
    if (R % 2 == 0)
    {
        auto [nh1, nr1, nc1] = transform(h1, r1, c1, H, R, C, 1);
        auto [nh2, nr2, nc2] = transform(h2, r2, c2, H, R, C, 1);
        if (nh1 != -1 && nr1 != -1 && nc1 != -1 && nh2 != -1 && nr2 != -1 && nc2 != -1)
        {
            if (nh1 == h1 && nr1 == r1 && nc1 == c1 && nh2 == h2 && nr2 == r2 && nc2 == c2)
            {
                if (nr1 == nr2 && nc1 == nc2)
                    ans = min(ans, abs(nh1 - nh2));
                return;
            }
            else
                bt(2 * H, R / 2, C, nh1, nr1, nc1, nh2, nr2, nc2);
        }
    }
    // gap ngang xuong duoi
    if (R % 2 == 0)
    {
        auto [nh1, nr1, nc1] = transform(h1, r1, c1, H, R, C, 2);
        auto [nh2, nr2, nc2] = transform(h2, r2, c2, H, R, C, 2);
        if (nh1 != -1 && nr1 != -1 && nc1 != -1 && nh2 != -1 && nr2 != -1 && nc2 != -1)
        {
            if (nh1 == h1 && nr1 == r1 && nc1 == c1 && nh2 == h2 && nr2 == r2 && nc2 == c2)
            {
                if (nr1 == nr2 && nc1 == nc2)
                    ans = min(ans, abs(nh1 - nh2));
                return;
            }
            else
                bt(2 * H, R / 2, C, nh1, nr1, nc1, nh2, nr2, nc2);
        }
    }
    // gap doc len tren
    if (C % 2 == 0)
    {
        auto [nh1, nr1, nc1] = transform(h1, r1, c1, H, R, C, 3);
        auto [nh2, nr2, nc2] = transform(h2, r2, c2, H, R, C, 3);
        if (nh1 != -1 && nr1 != -1 && nc1 != -1 && nh2 != -1 && nr2 != -1 && nc2 != -1)
        {
            if (nh1 == h1 && nr1 == r1 && nc1 == c1 && nh2 == h2 && nr2 == r2 && nc2 == c2)
            {
                if (nr1 == nr2 && nc1 == nc2)
                    ans = min(ans, abs(nh1 - nh2));
                return;
            }
            else
                bt(2 * H, R, C / 2, nh1, nr1, nc1, nh2, nr2, nc2);
        }
    }
    // gap doc xuong duoi
    if (C % 2 == 0)
    {
        auto [nh1, nr1, nc1] = transform(h1, r1, c1, H, R, C, 4);
        auto [nh2, nr2, nc2] = transform(h2, r2, c2, H, R, C, 4);
        if (nh1 != -1 && nr1 != -1 && nc1 != -1 && nh2 != -1 && nr2 != -1 && nc2 != -1)
        {
            if (nh1 == h1 && nr1 == r1 && nc1 == c1 && nh2 == h2 && nr2 == r2 && nc2 == c2)
            {
                if (nr1 == nr2 && nc1 == nc2)
                    ans = min(ans, abs(nh1 - nh2));
                return;
            }
            else
                bt(2 * H, R, C / 2, nh1, nr1, nc1, nh2, nr2, nc2);
        }
    }
}

void solve()
{
    if ((R & 1) && (C & 1))
    {
        for (int iq = 1; iq <= q; iq++)
        {
            auto [r1, c1, r2, c2] = queries[iq];
            if (r1 == r2 && c1 == c2)
                cout << "0\n";
            else
                cout << "-1\n";
        }
        return;
    }
    for (int iq = 1; iq <= q; iq++)
    {
        auto [r1, c1, r2, c2] = queries[iq];
        ans = 1e9;
        if (r1 == r2 && c1 == c2)
        {
            cout << "0\n";
            continue;
        }
        bt(1, R, C, 0, r1, c1, 0, r2, c2);
        if (ans >= 1e9)
            cout << "-1\n";
        else
            cout << ans << "\n";
    }
}

void read()
{
    cin >> R >> C >> q;
    for (int i = 1; i <= q; i++)
        cin >> queries[i].r1 >> queries[i].c1 >> queries[i].r2 >> queries[i].c2;
}

void file()
{
    if (fopen("FOLD2D.INP", "r"))
    {
        freopen("FOLD2D.INP", "r", stdin);
        freopen("FOLD2D.OUT", "w", stdout);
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