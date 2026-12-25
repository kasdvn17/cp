#include <bits/stdc++.h>
#define i128 __int128_t
#define int long long
#define MAXX 100005
using namespace std;

int n, k, M, q, a[MAXX];
vector<int> curs, cur2;

int ask(int x) {
    int res;
    cout << "QUERY " << x << endl;
    cout.flush();
    cin >> res;
    return res;
}

void answer() {
    cout << "ANSWER ";
    vector<int> vec2;
    for(auto x : curs)
        vec2.push_back(x);
    for(auto x : cur2)
        vec2.push_back(x);
    sort(vec2.begin(), vec2.end());
    for(auto x : vec2)
        cout << x << " ";
    cout << endl;
    cout.flush();
}

void impossible() {
    cout << "IMPOSSIBLE" << endl;
    cout.flush();
}

void solve() {
    i128 tot = 0;
    for(int i = 1; i <= k; i++)
        a[i] = ask(i), tot = tot + a[i], curs.push_back(i);
    if(tot >= M && tot <= 2 * M) return answer();
    if(a[k] >= M) return impossible();
    int l = k + 1, r = n, pos = k;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(ask(mid) <= M) pos = mid, l = mid + 1;
        else r = mid - 1;
    }
    if(pos + 1 <= n) {
        int z = ask(pos + 1);
        if(M <= tot - a[k] + z && tot - a[k] + z <= 2 * M) {
            curs.pop_back();
            curs.push_back(pos + 1);
            return answer();
        }
    }
    int cur = k;
    for(int i = pos; i >= max(pos - k + 1, k + 1); i--) {
        tot = tot - a[cur] + ask(i);
        curs.pop_back();
        cur2.push_back(i);
        cur--;
        if(tot >= M && tot <= 2 * M) return answer();
    }
    impossible();
}

void read() {
    cin >> n >> k >> M >> q;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}