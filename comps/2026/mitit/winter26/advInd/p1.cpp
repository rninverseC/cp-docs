#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	int n; cin >> n;
	vector<int> pos(n + 1), neg(n + 1);
	int zero = 0;
	for(int i = 1; i <= n; i++){
		int val; cin >> val;
		if(val > 0){
			pos[val] = i;
		}
		else if (val < 0){
			neg[-val] = i;
		}
		else zero = i;
	}
	if(zero){
		cout << 1 << ' ' << zero << endl;
		return;
	}
	for(int i = 1; i <= n; i++){
		if(pos[i] && neg[i]){
			cout << 2 << ' ' << pos[i] << ' ' << neg[i] << endl;
			return;
		}
	}
	if(neg[1]) swap(pos, neg);
	for(int i = 2; i < n; i++){
		if(pos[i] && neg[i + 1]){
			cout << 3 << ' ' << pos[1] << ' ' << pos[i] << ' ' << neg[i + 1] << endl;
			return;
		}
	}
	int last = 1;
	while(last < n && neg[last + 1]) last++;
	if(last >= 4 && last < n){
		cout << 3 << ' ' << neg[2] << ' ' << neg[last-1] << ' ' << pos[last + 1] << endl;
	}
	else if(last == 3 && n >=5){
		cout << 3 << ' ' << neg[2] << ' ' << neg[3] << ' ' << pos[5] << endl;
	}
	else if(last == 3 && n == 4){
		cout << 4 << ' ' << pos[1] << ' '<< neg[2] << ' '  << neg[3] << ' ' << pos[4] << endl;
	}
	else cout<< -1 << endl;

}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin >> t;
	while(t--) solve();
}
