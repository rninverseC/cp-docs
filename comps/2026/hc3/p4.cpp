#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll square(ll n){
	ll root = sqrtl(n);
	while(root*root<n){
		root++;
	}
	while((root-1)*(root-1) >= n) root--;
	return root*root;
}

void solve(){
	//1 2 3
	//1 = perfect square
	//2 = x
	//3 r-l<=2
	ll r,l;
	cin>>l>>r;
	ll ans = LLONG_MAX;
	ans = min(ans, square(l) -l+1);
	ans = min(ans, square(r)-r+1);
	if(square(l) <= r){
		cout<<1<<endl;
		return;
	}
	if(square(l+1) <= r+1){
		cout<<2<<endl;
		return;
	}
	if(r-l >=2){
		ans = min(ans,3LL);
	}
	if(r-l==1){
		ll mult = l*r;
		ans = min(ans, square(mult) - mult +2);
	}
	cout<<ans<<endl;
}
	

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>>t;
	while(t--) solve();
}
