#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	int n; cin>>n;
	vector<int> arr(n);
	for(int i = 0; i< n; i++){
		cin>>arr[i];
	}
	int ans=1;
	for(int i = 0; i<n; i++){
		map<int, int> f;
		int mx =0;
		for(int j = i; j<n; j++){
			f[arr[j]]++;
			mx = max(mx, f[arr[j]]);
			int length = j-i+1;
			if(mx*2 >= length){
				ans=max(ans,length);
			}
		}
	}
	cout<<ans<<endl;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>>t;
	while(t--) solve();
}

