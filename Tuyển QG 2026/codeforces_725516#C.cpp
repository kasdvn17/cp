#include <bits/stdc++.h>
#define MAXX 130
#define SL 128
using namespace std;

bool diff[10];
vector<int> hasBit[10], noBit[10];

char ask(vector<int>& x, vector<int>& y) {
	cout << "COMPARE " << x.size() << " ";
	for(auto v : x)
		cout << v << " ";
	cout << y.size() << " ";
	for(auto v : y)
		cout << v << " ";
	cout << endl;
	fflush(stdout);
	char ans;
	cin >> ans;
	return ans;
}

void process() {
	for(int i = 0; i <= 7; i++)
		diff[i] = false;
	vector<int> diffbitarr;
	for(int bit = 0; bit < 7; bit++) {
		char v = ask(hasBit[bit], noBit[bit]);
		if(v == '=')
			continue;
		diff[bit] = true;
		if(v == '<') diffbitarr = hasBit[bit];
		else diffbitarr = noBit[bit];
	}
	for(int i = 1; i <= 4; i++) {
		if(diffbitarr.size() == 1)
			break;
		vector<int> first, mid, last;
		if(diffbitarr.size() == 2) {
			first = {diffbitarr[0]};
			mid = {diffbitarr[1]};
			char v = ask(first, mid);
			if(v == '>') diffbitarr = mid;
			else diffbitarr = first;
			break;
		}
		int fmsz = diffbitarr.size() / 3;
		if(fmsz * 3 + 1 < diffbitarr.size())
			fmsz++;
		for(int j = 1; j <= diffbitarr.size(); j++) {
			if(j >= 1 && j <= fmsz) first.push_back(diffbitarr[j - 1]);
			else if(j >= fmsz + 1 && j <= 2 * fmsz) mid.push_back(diffbitarr[j - 1]);
			else last.push_back(diffbitarr[j - 1]);
		}
		char v = ask(first, mid);
		if(v == '=') diffbitarr = last;
		else if(v == '>') diffbitarr = mid;
		else if(v == '<') diffbitarr = first;
	}
//	cout << diffbitarr.size() << " " << diffbitarr[0] << "\n";
	int nang = 0, cur = diffbitarr[0] - 1;
	for(int i = 0; i < 7; i++) {
		if(diff[i] == 0) {
			if(cur >> i & 1)
				nang |= 1 << i;
		} else {
			if(cur >> i & 1) {}
			else nang |= 1 << i;
		}
	}
	cout << "ANSWER " << cur + 1 << " " << nang + 1 << endl;
	fflush(stdout);
}

void preprocess() {
	for(int i = 0; i < 128; i++) {
		int tmp = i, nmm = i + 1;
		for(int cur = 0; cur < 7; cur++) {
			if(tmp >> cur & 1) hasBit[cur].push_back(nmm);
			else noBit[cur].push_back(nmm);
		}
	}
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	preprocess();
	int t;
	cin >> t;
	while(t--)
		process();
}