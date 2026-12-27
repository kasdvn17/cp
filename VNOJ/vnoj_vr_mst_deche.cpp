#include <bits/stdc++.h>
#define MAXX 100005
#define int long long
using namespace std;

struct DC {
	int x, y, z, ori;
};

int n, res, par[MAXX], top[MAXX];
DC a[MAXX], sx[MAXX], sy[MAXX], sz[MAXX];
vector<pair<int, pair<DC, DC>>> edgex, edgey, edgez;

int find_set(int xx) {
	if(par[xx] == xx)
		return xx;
	return par[xx] = find_set(par[xx]);
}

void join(int x, int y) {
	x = find_set(x), y = find_set(y);
	if(x == y)
		return;
	if(top[x] > top[y])
		swap(x, y);
	top[y] += top[x];
	par[x] = y;
}

bool cmp1(DC a, DC b) {
	return a.x < b.x;
}

bool cmp2(DC a, DC b) {
	return a.y < b.y;
}

bool cmp3(DC a, DC b) {
	return a.z < b.z;
}

bool cmp4(pair<int, pair<DC, DC>> a, pair<int, pair<DC, DC>> b) {
	return a.first < b.first;
}

void solve() {
	for(int i = 1; i <= n; i++)
		par[i] = i, top[i] = 1;
	sort(sx + 1, sx + n + 1, cmp1);
	sort(sy + 1, sy + n + 1, cmp2);
	sort(sz + 1, sz + n + 1, cmp3);
	for(int i = 1; i < n; i++) {
		edgex.push_back({sx[i + 1].x - sx[i].x, {sx[i], sx[i + 1]}});
		edgey.push_back({sy[i + 1].y - sy[i].y, {sy[i], sy[i + 1]}});
		edgez.push_back({sz[i + 1].z - sz[i].z, {sz[i], sz[i + 1]}});
	}
	sort(edgex.begin(), edgex.end(), cmp4);
	sort(edgey.begin(), edgey.end(), cmp4);
	sort(edgez.begin(), edgez.end(), cmp4);
// 	cerr << edgex.size() << "\n";
  // for(auto xx : edgex)
  //   cout << xx.first << " " << xx.second.first.ori << " " << xx.second.second.ori << "\n";
  // for(auto xx : edgey)
  //   cout << xx.first << " " << xx.second.first.ori << " " << xx.second.second.ori << "\n";
  // for(auto xx : edgez)
  //   cout << xx.first << " " << xx.second.first.ori << " " << xx.second.second.ori << "\n";
	int i = 0, j = 0, z = 0;
	while(i < n - 1 || j < n - 1 || z < n - 1) {
		pair<pair<int, int>, pair<int, int>> chosen = {{1e18, -1}, {1e18, 1e18}};
		while(i < n - 1 && find_set(edgex[i].second.first.ori) == find_set(edgex[i].second.second.ori))
			i++;
		if(i < n - 1)
			chosen = min(chosen, {{edgex[i].first, 1}, {edgex[i].second.first.ori, edgex[i].second.second.ori}});
		while(j < n - 1 && find_set(edgey[j].second.first.ori) == find_set(edgey[j].second.second.ori))
			j++;
		if(j < n - 1)
			chosen = min(chosen, {{edgey[j].first, 2}, {edgey[j].second.first.ori, edgey[j].second.second.ori}});
		while(z < n - 1 && find_set(edgez[z].second.first.ori) == find_set(edgez[z].second.second.ori))
			z++;
		if(z < n - 1)
			chosen = min(chosen, {{edgez[z].first, 3}, {edgez[z].second.first.ori, edgez[z].second.second.ori}});
		if(chosen.first.second == -1)
			break;
		join(chosen.second.first, chosen.second.second);
		res += chosen.first.first;
		if(chosen.first.second == 1) i++;
		else if(chosen.first.second == 2) j++;
		else z++;
	}
	cout << res;
}

void read() {
	cin >> n;
	for(int i = 1; i <= n; i++)
		cin >> a[i].x >> a[i].y >> a[i].z, a[i].ori = i,
		sx[i] = sy[i] = sz[i] = a[i];
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	read();
	solve();
}
