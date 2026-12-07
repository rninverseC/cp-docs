#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll ask(int l, int r){
	cout << "? " << l << ' ' << r << endl;
	ll x;
	if(!(cin >> x) || x == -1) exit(0);
	return x;
}

void solve(){
	int l;
	if(!(cin >> l) || l == -1) exit(0);
	vector<ll> arr(l + 1);
	int i = 1;
	for( ; i + 2 <= l; i += 3){
		ll l = ask(i, i + 1);
		ll r = ask(i + 1, i + 2);
		arr[i + 1] = gcd(l, r);
		arr[i] = l / arr[i + 1];
		arr[i + 2] = r / arr[i + 1];
	}
	for( ; i <= l; i++){
		arr[i] = ask(1, i) / arr[1];
	}
	cout << '!';
	for(int i = 1; i <= l; i++){
		cout << ' ' << arr[i];
	}
	cout << endl;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin >> t;
	while(t--) solve();
}
