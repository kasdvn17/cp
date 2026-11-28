#include <bits/stdc++.h>
#define ll long long
#define MAXX 200005
using namespace std;

int n, sz, sz2, pass[MAXX], trie[26][MAXX], trie2[26][MAXX];
int ttbn[MAXX];
ll res;
bool ibig[MAXX];
int pass2[MAXX], edt2[MAXX];
vector<int> vend[MAXX];
string str2[MAXX], rev[MAXX];

void insert_string(string& str, int idx) {
	int u = 0;
	for(int i = 0; i < str.length(); i++) {
		char ch = str[i];
        int c = ch - 'a';
		if(!trie[c][u])
			trie[c][u] = ++sz, ttbn[sz] = i + 1;
		u = trie[c][u];
		pass[u] += str.length();
	}
	vend[u].push_back(idx);
}

void insert_rev(string& str, int curprefix) {
    int u = 0;
    for(int i = 0; i < str.length(); i++) {
        char ch = str[i];
        int c = ch - 'a';
        if(!trie2[c][u])
            trie2[c][u] = ++sz2;
        u = trie2[c][u];
        pass2[u]++;
        if(pass2[u] >= 2) {
            ll tmp = curprefix;
            tmp *= pass2[u];
            tmp *= i + 1;
            res = max(res, tmp);
        }
    }
}

void del_rev(string& str) {
    int u = 0;
    for(int i = 0; i < str.length(); i++) {
        char ch = str[i];
        int c = ch - 'a';
        u = trie2[c][u];
        pass2[u]--;
    }
}

void add(int u, int curprefix) {
    for(auto idx : vend[u])
        insert_rev(rev[idx], curprefix);
    for(int c = 0; c < 26; c++)
        if(trie[c][u] && !ibig[trie[c][u]])
            add(trie[c][u], curprefix);
}

void del(int u) {
    for(auto idx : vend[u])
        del_rev(rev[idx]);
    for(int c = 0; c < 26; c++)
        if(trie[c][u] && !ibig[trie[c][u]])
            del(trie[c][u]);
}

void dfs(int u, int keep) {
    int mx = -1, big = -1;
    for(int c = 0; c < 26; c++) {
        if(!trie[c][u])
            continue;
        if(pass[trie[c][u]] > mx)
            mx = pass[trie[c][u]], big = trie[c][u];
    }
    for(int c = 0; c < 26; c++)
        if(trie[c][u] && trie[c][u] != big)
            dfs(trie[c][u], 0);
    if(big != -1)
        dfs(big, 1), ibig[big] = true;
    add(u, ttbn[u]);
    if(big != -1)
        ibig[big] = false;
    if(!keep)
        del(u);
}

void solve() {
    for(int i = 1; i <= n; i++)
		insert_string(str2[i], i);
    dfs(0, 0);
    cout << res;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> str2[i];
        rev[i] = str2[i];
        reverse(rev[i].begin(), rev[i].end());
    }
}

void file() {
    if(fopen("SPNAME.INP", "r")) {
        freopen("SPNAME.INP", "r", stdin);
        freopen("SPNAME.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}