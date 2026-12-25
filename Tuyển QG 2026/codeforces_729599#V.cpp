#include <bits/stdc++.h>
#define int long long
#define MAXX 2002
#define MOD 1000000007
using namespace std;

int n, m, res;
int h[MAXX], L[MAXX], R[MAXX];
char a[MAXX][MAXX];

void solve() {
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= m; j++)
            if(a[i][j] == '#') h[j] = 0;
            else h[j]++;
        stack<int> st;
        for(int j = 1; j <= m; j++) {
            while(st.size() && h[st.top()] >= h[j])
                st.pop();
            L[j] = st.size() ? st.top() + 1 : 1;
            st.push(j);
        }
        while(st.size()) st.pop();
        for(int j = m; j >= 1; j--) {
            while(st.size() && h[st.top()] > h[j])
                st.pop();
            R[j] = st.size() ? st.top() - 1 : m;
            st.push(j);
        }
        for(int j = 1; j <= m; j++) {
            int v1 = h[j] * (h[j] + 1) / 2;
            v1 %= MOD;
            int A = j - L[j] + 1, B = R[j] - j + 1;
            int v2 = (A * B) % MOD;
            v2 = (v2 * (A + B)) % MOD;
            v2 = (v2 * 500000004) % MOD;
            v2 = (v1 * v2) % MOD;
            res = (res + v2) % MOD;
        }
    }
    cout << res;
}

void read() {
    string str;
    cin >> n >> m;
    for(int i = 1; i <= n; i++) {
        cin >> str;
        for(int j = 1; j <= m; j++)
            a[i][j] = str[j - 1];
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}