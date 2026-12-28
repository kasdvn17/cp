#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

int n;
int L[MAXX], x[MAXX], v[MAXX];

// tim x, y: a * x + b * y = gcd(a, b)
int extgcd(int a, int b, int& x, int& y) {
    if(b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1, d = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

void solve() {
    int ans = 0, step = 1;
    for(int i = 1; i <= n; i++) {
        int b = L[i] - x[i], g = gcd(v[i], L[i]);
        if(b % g != 0) {
            cout << -1;
            return;
        }
        // tim thoi diem T dau tien thoa man i T * v[i] dong du b mod L[i]
        int ap = v[i] / g, bp = b / g, m = L[i] / g;
        int inv_a, y;
        extgcd(ap, m, inv_a, y);
        inv_a = ((inv_a % m) + m) % m;
        int r = (bp * inv_a) % m;
        // nhay
        int nxt = lcm(m, step);
        bool found = false;
        while(ans < nxt) {
            if(ans % m == r) {
                found = true;
                break;
            }
            ans += step;
        }
        if(!found) {
            cout << -1;
            return;
        }
        step = nxt;
    }
    if(ans == 0) {
        cout << step;
    } else cout << ans;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> L[i] >> x[i] >> v[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}