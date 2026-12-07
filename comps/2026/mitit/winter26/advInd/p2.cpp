#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	int n, m;
	cin >> n >> m;
	vector<string> grid(n);
	for(int i = 0; i < n; i++){
		cin >> grid[i];
	}
	int p = 0;
	int block = -1;
	for(int i = 0; i < n; i++){
		for(char x : grid[i]){
			p ^= (x == '1');
		}
		if(p ==0){
			block = -1;
			continue;
		}
		if(i == n - 1){
			cout << "NO" << endl;
			return;
		}
		int cnt = 0;
		int col = -1;
		for(int j = 0; j < m; j++){
			if(j != block && grid[i][j] == '1' && grid[i+1][j] == '1'){
				col = j;
				cnt++;
				if(cnt == 2) break;
			}
		}
		if(cnt == 0){
			cout << "NO" << endl;
			return;
		}
		block = (cnt ==1 ? col : -1);
	}
	cout << "YES"<< endl;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>> t;
	while(t--) solve();
}
