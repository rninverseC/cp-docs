#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	int m, i, t;
	cin >> m >> i >> t;
	if(m + t == 0){
		if(i == 1){
			cout << "YES" << endl;
			cout << 'I' << endl;
		}
		else {
			cout << "NO" << endl;
		}
		return;
	}
	string letter = "MT";
	if(m < t){
		swap(m, t);
		swap(letter[0], letter[1]);
	}
	int l = m + t;
	int low = (t == 0 ? 1 : 2);
	int high = 2 * t + (m > t);
	int same = min(i, l - low);
	int run = l - same;
	int end = i - same;
	if(run > high || end > 2){
		cout << "NO" << endl;
		return;
	}
	int extra[2] = {m - (run + 1) / 2, t - run / 2};
	string ans;
	ans.reserve(l + i);
	if(end > 0){
		ans += 'I';
	}
	for(int i = 0; i < run; i++){
		int idx = i % 2;
		char cur = letter[idx];
		ans += cur;
		while(extra[idx] > 0){
			ans += 'I';
			ans += cur;
			extra[idx]--;
		}
	}
	if(end == 2){
		ans += 'I';
	}
	cout << "YES" << endl;
	cout << ans << endl;

}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin >> t;
	while(t--) solve();
}
