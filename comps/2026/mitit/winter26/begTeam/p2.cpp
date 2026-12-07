#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	int n; cin >> n;
	vector<ll> arr(n);
	for(int i = 0; i < n; i++){
		cin >> arr[i];
	}
	for(int i = 1; i < n; i++){
		ll sum = arr[i-1] + arr[i];
		ll root = llround(sqrtl(sum));
		if(root * root != sum){
			cout << -1 << endl;
			return;
		}
	}
	vector<ll> shift(arr.begin()+1, arr.end());
	shift.push_back(arr[n-2]);
	for(int i = 0; i < n; i++){
		auto row = (i % 2 == 0 ? arr : shift);
		for(int j = 0; j < n; j++){
			if(j > 0) cout << ' ';
			cout << row[j];
		}
		cout << endl;
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>>t;
	while(t--) solve();
}
