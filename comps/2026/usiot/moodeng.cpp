#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
	//bfs through all the jump and slides?
	int n; cin>>n;
	vector<int> jump(n), slide(n), land(n), dist(n,-1);
	for(int &x : jump) cin>>x;
	for(int &x : slide) cin>>x;
	for(int i = n-1; i>=0; i--){
		land[i] = (slide[i] ==-1 ? i:land[slide[i]]);
	}
	vector<int> parent(n+1), size(n+1, 1), last(n+1);
	for(int i = 0; i<=n; i++){
		parent[i]=i;
	}
	for(int i = 0; i<=n; i++) last[i]=i;
	auto root= [&](int index){
		while(parent[index] != index){
			parent[index] = parent[parent[index]];
			index = parent[index];
		}
		return index;
	};
	queue<int> q;
	q.push(0);
	dist[0]=0;
	while(!q.empty()){
		int cur = q.front();
		q.pop();
		if(cur==n-1){
			break;
		}
		int index = last[root(cur+1)];
		while(index <= cur+jump[cur]){
			int nxt = land[index];
			if(dist[nxt] == -1){
				dist[nxt] = dist[cur] +1;
				q.push(nxt);
			}
			int l = root(index);
			int r=root(index+1);
			if(size[l] < size[r]) swap(l,r);
			parent[r] = l;
			size[l] += size[r];
			last[l] = max(last[l], last[r]);
			index = last[l];
		}
	}
	cout<<dist[n-1]<<endl;
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	solve();
}

