#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	//at least k-1, so u want to swap the same charege
	//add all up as the ans
	int n; cin>>n;
	vector<int> arr(n), charge(n);
	for(int i = 0; i<n; i++){
		cin>>arr[i];
		arr[i]--;
	}
	for(int i = 0; i<n; i++){
		cin>>charge[i];
	}
	vector<int> see(n,0);
	ll ans = 0;
	for(int i = 0; i<n; i++){
		if(see[i] != 0) continue;
		int cur = i;
		int len = 0;
		int change = 0;
		//chagne/2
		while(see[cur] ==0){
			see[cur] = 1;
			len++;
			int nxt = arr[cur];
			if(charge[cur] != charge[nxt]){
				change++;
			}
			cur = nxt;
		}
		ans += len-1+change/2;
	}
	cout<<ans<<endl;
	
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>>t;
	while(t--) solve();
}
