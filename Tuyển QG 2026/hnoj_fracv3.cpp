#include <bits/stdc++.h>
#define int long long
#define MAXX 500005
using namespace std;

int h, k, res, P2[64], num[MAXX], aa[MAXX];
pair<int, int> f[MAXX];
vector<int> valid;
deque<int> dq;

bool check(int x, int y) {
    if(x == 1 && y == 0) return false;
    if(x == 0 && y == 1) return false;
    if(x == 1 && y == 1) return false;
    return true;
}

int proc(int p, int q) {
    int cur = 1;
    while(check(p, q)) {
        if(p < q) {
            int stepp = floor((q - 1) / p);
            cur *= P2[stepp];
            q %= p;
        } else {
            int stepp = floor((p - 1) / q);
            cur = cur * P2[stepp] + P2[stepp] - 1;
            p %= q;
        }
    }
    return cur;
}

void solve() {
    P2[0] = 1;
    for(int i = 1; i <= 60; i++)
        P2[i] = P2[i - 1] * 2;
    for(int i = 1; i <= k; i++)
        valid.push_back(proc(f[i].first, f[i].second));
    sort(valid.begin(), valid.end(), greater<int>());
    valid.erase(unique(valid.begin(), valid.end()), valid.end());
    int l = 0;
    while(l < valid.size()) {
        int arv = valid[l];
        if(dq.empty() || dq.front() < arv) {
            res++;
            arv /= 2;
            dq.push_back(arv);
            l++;
        } else if(dq.front() == arv) {
            l++;
        } else {
            res++;
            int z = dq.front();
            while(dq.size() && dq.front() == z) dq.pop_front();
            z /= 2;
            dq.push_back(z);
        }
    }
    while(dq.size() > 1 && dq.front() != dq.back()) {
        int v = dq.front();
        while(dq.size() && dq.front() == v) dq.pop_front();
        v /= 2;
        res++;
        dq.push_back(v);
    }
    cout << res;
}

void read() {
    cin >> h >> k;
    for(int i = 1; i <= k; i++)
        cin >> f[i].first >> f[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}