#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, x;

int ask(int x) {
    cout << "? " << x << endl;
    cout.flush();
    int zz;
    cin >> zz;
    return zz;
}

void solve() {
    vector<int> vec;
    int mod = ask(2);
    int l = 1, r = 1e9 + 1, ans = 1;
    if(mod == 0) {
        // n chan => x le
        while(r - l > 2) {
            int mid = (l + r) / 2;
            if(mid % 2 == 0) mid++;
            if(ask(mid) == 0) r = mid;
            else ans = l = mid;
        }
        cout << "! " << ans + 1;
    } else {
        // n le => x chan
        // se lay 2 * mid + 1;
        while(r - l > 2) {
            int mid = (l + r) / 2;
            if(mid % 2 == 0) mid++;
            if(ask(mid) == 1) r = mid;
            else ans = l = mid;
        }
        cout << "! " << ans;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    solve();
}