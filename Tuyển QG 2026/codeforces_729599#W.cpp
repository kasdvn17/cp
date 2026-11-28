#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, ans[MAXX], a[MAXX];
int pf1[MAXX], pf2[MAXX], pf31[MAXX], pf32[MAXX];
stack<int> st;

void upd(int l, int r, int pos) {
    int lenn = r - l + 1;
    // dem so doan di qua pos nam trong khoang l, r
    int L = pos - l + 1, R = r - pos + 1;
    if(L > R) swap(L, R);
    // 1 <= v <= L thi so doan do dai v = v
    // for(int v = 1; v <= L; v++)
    //     ans[v] += v * a[pos];
    pf1[1] += a[pos];
    pf1[L + 1] -= a[pos];
    // L < v <= R
    // for(int v = L + 1; v <= R; v++)
        // ans[v] += L * a[pos];
    pf2[L + 1] += L * a[pos];
    pf2[R + 1] -= L * a[pos];
    // R < v <= lenn
    // for(int v = R + 1; v <= lenn; v++)
    //     ans[v] += (lenn + 1) * a[pos] - v * a[pos];
    pf1[R + 1] -= a[pos];
    pf1[lenn + 1] += a[pos];
    pf2[R + 1] += (lenn + 1) * a[pos];
    pf2[lenn + 1] -= (lenn + 1) * a[pos];
}

void solve() {
    // solve max
    for(int i = 1; i <= n; i++) {
        while(st.size() && a[st.top()] <= a[i]) {
            int rig = st.top();
            st.pop();
            int nxt = st.empty() ? 1 : st.top() + 1;
            upd(nxt, i - 1, rig);
        }
        st.push(i);
    }
    while(st.size()) {
        int rig = st.top();
        st.pop();
        int nxt = st.empty() ? 1 : st.top() + 1;
        upd(nxt, n, rig);
    }
    for(int i = 1; i <= n; i++) {
        pf1[i] += pf1[i - 1];
        pf2[i] += pf2[i - 1];
        ans[i] += pf2[i] + pf1[i] * i;
    }
    for(int i = 1; i <= n; i++)
        pf1[i] = pf2[i] = 0;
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
    for(int i = 1; i <= n; i++)
        a[i] = -a[i];
    solve();
    for(int i = 1; i <= n; i++)
        cout << ans[i] << " ";
}