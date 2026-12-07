#include <bits/stdc++.h>
using namespace std;

int x, step, cnt;

void solve() {
    step = 5, cnt = 0;
    while(x > 0) {
        if((x - step) >= 0) {
            x = x - step;
            cnt++;
        } else {
            step--;
        }
    }
    cout << cnt;
}

void read() {
    cin >> x;
}

signed main(){
    read();
    solve();
}
