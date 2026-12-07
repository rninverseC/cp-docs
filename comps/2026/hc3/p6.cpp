#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	ll n, k; cin>>n>>k;
	//pcik some some number from dp that there product = x
	//in the beginning =1
	vector<int> arr(n);
	for(int i = 0; i<n; i++){
		cin>>arr[i];
	}
	vector<char> dp(k+1,0);
	dp[1]=1;
	for(int i = 0; i<n; i++){
		int num = arr[i];
		if(num==1 || num >k) continue;
		for(int j = k/num; j>=1; j--){
			if(dp[j]!=0){
				dp[j*num] = 1;
			}
		}
	}
	for(int i = k; i>=1; i--){
		if(dp[i]!=0){
			cout<<i<<endl;
			return;
		}
	}
}//onk


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>>t;
	while(t--) solve();
}
