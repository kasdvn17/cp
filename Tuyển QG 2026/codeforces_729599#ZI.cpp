#include <bits/stdc++.h>
#define ll long long
#define i128 __int128_t
using namespace std;

const ll MAX_ANS = 2000000000000000000LL; // 2 * 10^18

ll gcd_ll(ll a, ll b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

ll count_valid(ll X, int m, const vector<ll>& a) {
    ll total = X;
    for (int mask = 1; mask < (1 << m); ++mask) {
        ll lcm_val = 1;
        int bits = 0;
        bool overflow = false;

        for (int i = 0; i < m; ++i) {
            if ((mask >> i) & 1) {
                bits++;
                ll g = gcd_ll(lcm_val, a[i]);
                i128 next_lcm = (i128)(lcm_val / g) * a[i];
                if (next_lcm > X) {
                    overflow = true;
                    break;
                }
                lcm_val = (ll)next_lcm;
            }
        }

        if (!overflow) {
            if (bits % 2 == 1) total -= X / lcm_val;
            else total += X / lcm_val;
        }
    }
    return total;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int m;
    ll K;
    cin >> m >> K;

    vector<ll> a(m);
    for (int i = 0; i < m; ++i) {
        cin >> a[i];
    }

    ll low = 1, high = MAX_ANS, ans = MAX_ANS;
    while (low <= high) {
        ll mid = low + (high - low) / 2;
        if (count_valid(mid, m, a) >= K) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << ans;
}