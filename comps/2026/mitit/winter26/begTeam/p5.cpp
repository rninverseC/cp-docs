#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
#define all(x) (x).begin(),(x).end()

void solve(){
	int k; cin >> k;
	vector<int> next(k + 1), way(k + 1), rem(k + 1);
	for(int i = 1; i <= k; i++){
		cin >> next[i];
		rem[next[i]]++;
	}
	for(int i = 1; i <= k; i++){
		cin >> way[i];
	}
	vector<int> stk;
	for(int i = 1; i <= k; i++){
		if(rem[i] == 0){
			stk.pb(i);
		}
	}
	while(!stk.empty()){
		int cur = stk.back();
		stk.pop_back();
		int nxt = next[cur];
		rem[nxt]--;
		if(rem[nxt] == 0){
			stk.pb(nxt);
		}
	}
	bool l = false;
	bool r = false;
	for(int i = 1; i <=k; i++){
		if(rem[i] == 0) continue;
		bool l1 = true;
		bool r1 = true;
		int cur =i;
		while(rem[cur] > 0){
			l1 = l1 && (way[cur] == -1);
			r1 = r1 && (way[cur] ==1);
			rem[cur] = 0;
			cur = next[cur];
		}
		l = l || l1;
		r = r || r1;
	}
	if(l && r){
		cout << "NO" << endl;
	}
	else cout<<"YES"<<endl;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>>t;
	while(t--) solve();
}
