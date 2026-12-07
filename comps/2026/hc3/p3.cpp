#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	ll n,c,r;
	cin>>n>>c>>r;
	if(n==1) cout<<0<<endl;
	else if(n==2) cout<< -1 << endl;
	else if(n==3 && r==2 && c==2) cout<<-1<<endl;
	else if((r==1 || r==n) && (c==1 || c==n)) cout<<1<<endl;
	else if(n==4 && ( r==2 || r==3) && (c==2 || c==3)) cout<<3<<endl;
	else cout<<2<<endl;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>>t;
	while(t--) solve();
}
