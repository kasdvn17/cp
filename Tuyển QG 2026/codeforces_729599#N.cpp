#include <bits/stdc++.h>
#define int long long
#define ll long long
#define MAXX 200005
using namespace std;

struct O {
    ll st, en, sl;
};

struct Ev {
    int time, idx, type;
    // type = 1: start
    // type = 2: end
};

ll n;
int rmn[3 * MAXX];
bool done[3 * MAXX];
vector<Ev> events;
O orders[MAXX];

bool check(int cpm) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> sords;
    // cnt per minute => cpm :)) hay k
    for(int i = 1; i <= n; i++) {
        done[i] = false;
        rmn[i] = orders[i].sl;
    }
    Ev fe = events.front();
    sords.push({orders[fe.idx].en, fe.idx});
    for(int k = 1; k < events.size(); k++) {
        Ev ce = events[k];
        int has = (ce.time - events[k - 1].time) * cpm;
        while(has > 0 && sords.size()) {
            int fidx = sords.top().second;
            if(rmn[fidx] > has) {
                rmn[fidx] -= has;
                has = 0;
            }
            else {
                done[fidx] = true;
                has -= rmn[fidx];
                rmn[fidx] = 0;
                sords.pop();
            }
        }
        if(ce.type == 1)
            sords.push({orders[ce.idx].en, ce.idx});
        if(ce.type == 2 && !done[ce.idx])
            return false;
    }
    return sords.empty();
}

bool cmp(Ev x, Ev y) {
    return x.time < y.time;
}

void solve() {
    for(int i = 1; i <= n; i++) {
        events.push_back({orders[i].st, i, 1});
        events.push_back({orders[i].en, i, 2});
    }
    sort(events.begin(), events.end(), cmp);
    int l = 1, r = 2e9, ans = r;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(check(mid))
            ans = mid, r = mid - 1;
        else
            l = mid + 1;
    }
    ll ans2 = (ll)ans;
    cout << ans2;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> orders[i].st >> orders[i].en >> orders[i].sl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}