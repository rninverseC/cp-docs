#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	int n; cin>>n;
	vector<int> arr(n);
	for(int i = 0; i<n; i++){
		cin>>arr[i];
	}
	int ans = 1;
	for(int i = 0; i<n; i++){
		int mx = 0, cnt=0;
		for(int j = i; j<n; j++){
			if(arr[j] > mx){
				mx = arr[j];
				cnt=1;
			}
			else if(arr[j] ==mx){
				cnt++;
			}
			int length = j-i+1;
			if(cnt*2>= length){
				ans = max(ans,length);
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
