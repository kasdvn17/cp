#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, MOD, ans;
int sz[MAXX], del[MAXX];
int pow10[MAXX], inv10[MAXX];
map<int, int> cnt;
vector<pair<int, int>> path[MAXX];

int extgcd(int a, int b, int& x, int& y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }
  int x1, y1;
  int d = extgcd(b, a % b, x1, y1);
  x = y1;
  y = x1 - y1 * (a / b);
  return d;
}

int inv(int a, int m) {
  int x, y;
  extgcd(a, m, x, y);
  return (x % m + m) % m;
}

void dfs(int x, int p) {
  sz[x] = 1;
  for (auto edge : path[x]) {
    int v = edge.first;
    if (v != p && !del[v]) {
      dfs(v, x);
      sz[x] += sz[v];
    }
  }
}

int centroid(int x, int p, int total) {
  for (auto edge : path[x]) {
    int v = edge.first;
    if (v != p && sz[v] > total / 2 && !del[v]) {
      return centroid(v, x, total);
    }
  }
  return x;
}

void dfs3(int x, int p, int up_val, int down_val, int depth) {
  int tar = (-down_val % MOD + MOD) % MOD;
  tar = (tar * inv10[depth]) % MOD;
  auto it = cnt.find(tar);
  if (it != cnt.end()) ans += it->second;
  for (auto [v, w] : path[x])
    if (v != p && !del[v])
      dfs3(v, x, (up_val + w * pow10[depth]) % MOD, (down_val * 10 + w) % MOD,
           depth + 1);
}

void dfs2(int x, int p, int up_val, int down_val, int depth, bool first) {
  if (first && up_val == 0) ans++;
  cnt[up_val]++;
  for (auto [v, w] : path[x])
    if (v != p && !del[v])
      dfs2(v, x, (up_val + w * pow10[depth]) % MOD, (down_val * 10 + w) % MOD,
           depth + 1, first);
}

void updateAns(int root) {
  cnt.clear();
  cnt[0] = 1;
  for (auto [v, w] : path[root])
    if (!del[v]) {
      dfs3(v, root, w % MOD, w % MOD, 1);
      dfs2(v, root, w % MOD, w % MOD, 1, true);
    }
  cnt.clear();
  for (int i = (int)path[root].size() - 1; i >= 0; i--) {
    int v = path[root][i].first;
    int w = path[root][i].second;
    if (!del[v]) {
      dfs3(v, root, w % MOD, w % MOD, 1);
      dfs2(v, root, w % MOD, w % MOD, 1, false);
    }
  }
}

void proc(int u) {
  dfs(u, -1);
  int total = sz[u];
  int root = centroid(u, -1, total);
  updateAns(root);
  del[root] = 1;
  for (auto v : path[root])
    if (!del[v.first]) proc(v.first);
}

void solve() {
  pow10[0] = 1;
  inv10[0] = 1;
  int inv10_1 = inv(10, MOD);
  for (int i = 1; i <= n; i++) {
    pow10[i] = (pow10[i - 1] * 10) % MOD;
    inv10[i] = (inv10[i - 1] * inv10_1) % MOD;
  }
  proc(1);
  cout << ans << "\n";
}

void read() {
  cin >> n >> MOD;
  for (int i = 1; i < n; i++) {
    int u, v, l;
    cin >> u >> v >> l;
    u++, v++;
    path[u].push_back({v, l});
    path[v].push_back({u, l});
  }
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0), cout.tie(0);
  read();
  solve();
}