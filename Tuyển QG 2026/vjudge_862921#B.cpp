#include <bits/stdc++.h>
using namespace std;

int t, type;
string str;

void solve() {
    cin >> type >> t;
    while(t--) {
        if(type == 1) {
            cin >> str;
            int sum = 0;
            for(auto ch : str)
                sum += ch - '0';
            int d = 0;
            for(int i = str.size() - 1; i >= 0; i--) {
                if(sum % 2000 <= 1)
                    break;
                sum -= str[i] - '0';
                d++;
            }
            cout << d << " " << (int)(sum / 2000) * 2 + sum % 2000 << "\n";
        } else {
            int info;
            cin >> info >> str;
            int summ = info % 2 + (int)(info / 2) * 2000;
            for(auto ch : str)
                summ += ch - '0';
            cout << summ << "\n";
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    solve();
}