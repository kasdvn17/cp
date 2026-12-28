// #include "asktreelib.h"
using namespace std;

int d[100002];
vector<int> group[100002];

// int ASK(vector<int> S) {
//     return 0;
// }

// void ANSWER(int u, int v) {}

void SOLVE(int n) {
    for(int i = 0; i <= n; i++)
        group[i].clear();
    if(n > 1000) {
        pair<int, int> mx = {-1, 1};
        for(int i = 2; i <= n; i++)
            mx = max(mx, {ASK({1, i}), i});
        int root = mx.second;
        group[0] = {root};
        for(int i = 1; i <= n; i++) {
            if(i == root) continue;
            d[i] = ASK({i, root});
            group[d[i]].push_back(i);
        }
        for(int i = 1; i < n; i++)
            ANSWER(group[i][0], group[i - 1][0]);
    } else {
        vector<int> global = {1};
        for(int i = 2; i <= n; i++) {
            d[i] = ASK({1, i});
            group[d[i]].push_back(i);
            if(d[i] == 1)
                ANSWER(1, i);
        }
        for(int kc = 2; kc < n; kc++) {
            if(group[kc].empty())
                break;
            for(auto idx : group[kc]) {
                int lo = 0, hi = group[kc - 1].size() - 1, ans = -1;
                while(lo <= hi) {
                    int mid = (lo + hi) >> 1;
                    vector<int> vv = global;
                    for(int j = lo; j <= mid; j++) vv.push_back(group[kc - 1][j]);
                    vv.push_back(idx);
                    int aa = ASK(vv);
                    if(aa == vv.size() - 1) ans = mid, hi = mid - 1;
                    else lo = mid + 1;
                }
                ANSWER(group[kc - 1][ans], idx);
            }
            for(auto idx : group[kc - 1])
                global.push_back(idx);
        }
    }
}