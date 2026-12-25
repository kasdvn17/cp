#include <bits/stdc++.h>
#define int long long
#define MOD 1000000007
#define MAXX 102
using namespace std;

struct M {
    int arr[MAXX][MAXX];
};

int n, m, k;
M matrix;

M mul(M a, M b) {
  M res;
  for(int i = 0; i < n; i++)
    for(int j = 0; j < n; j++)
    {
      res.arr[i][j] = 0;
      for(int k = 0; k < n; k++)
        res.arr[i][j] = (res.arr[i][j] + ((a.arr[i][k] * b.arr[k][j]) % MOD)) % MOD;
    }
  return res;
}

M pow2(M a, int k) {
  if(k == 1) return a;
  M tmp = pow2(a, k / 2);
  tmp = mul(tmp, tmp);
  if(k & 1)
    tmp = mul(tmp, a);
  return tmp;
}

void solve() {
    matrix = pow2(matrix, k);
    int tot = 0;
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            tot = (tot + matrix.arr[i][j]) % MOD;
    cout << tot;
}

void read() {
    cin >> n >> m >> k;
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        matrix.arr[u - 1][v - 1] = 1;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}