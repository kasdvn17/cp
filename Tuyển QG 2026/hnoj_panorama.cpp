#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, a[MAXX], res[MAXX];
int L[MAXX], R[MAXX];
int pf[MAXX];
stack<int> st;

void solve() {
    for(int i = n; i >= 1; i--) {
        while(st.size() && a[st.top()] <= a[i])
            st.pop();
        R[i] = (st.empty() ? n : st.top() - 1);
        st.push(i);
    }
    while(st.size()) st.pop();
    st.push(0);
    for(int i = 1; i <= n; i++) {
        while(st.size() && a[st.top()] <= a[i])
            st.pop();
        int L = (st.empty() ? 1 : st.top() + 1);
        st.push(i);
        int lo = 1, hi = i - L + 1;
        pf[lo] += R[i] - i + 1;
        pf[hi + 1] -= R[i] - i + 1;
    }
    for(int i = 1; i <= n; i++)
        pf[i] += pf[i - 1];
    for(int i = 1; i <= n; i++)
        cout << pf[i] << " ";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}