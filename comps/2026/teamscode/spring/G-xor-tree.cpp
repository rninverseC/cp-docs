#ifndef CP_LIBRARY_TEMPLATE_H
#define CP_LIBRARY_TEMPLATE_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <numeric>
#include <cmath>
#include <cstring>
#include <climits>
#include <cstdint>

using namespace std;

#ifdef DEBUG
#define dbg(...)                                           \
    cerr << "L" << __LINE__ << " [" << #__VA_ARGS__ << "]" \
         << ": ";                                          \
    [](auto&& __a, auto&&... __b) -> void {                \
        cerr << __a;                                       \
        ((cerr << " | " << __b), ...);                    \
        cerr << endl;                                      \
    }(__VA_ARGS__);
#else
#define cerr   \
    if (false) \
    cerr
#define dbg(...)
#endif

using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;
using ld = long double;

#define endl '\n'
#define sz(x) int((x).size())

#endif

void solve(){
    int n,m;
    cin >>n>>m;

    vector<vector<pair<int,int>>> graph(n+1);

    for(int i=0; i<m; i++){
        int u,v,w;
        cin >>u>>v>>w;
        graph[u].push_back({v,w});
        graph[v].push_back({u,w});
    }

    vector<int> lab(n+1, 0);
    vector<int> seen(n+ 1,0);
    for(int j = 1; j <=n; j++){
        if(seen[j]) continue;
        queue<int> q;
        q.push(j);
        seen[j]= 1;


        while(!q.empty()){
            int u= q.front();
            q.pop();
            for(auto [v,w]:graph[u]){
                if(!seen[v]){
                    seen[v]= 1;
                    lab[v] =lab[u]^ w;
                    q.push(v);
                }
                else if((lab[u]^ lab[v])!= w){
                    cout <<"NO"<<endl;
                    return;
                }
            }
        }
    }
    cout <<"YES"<< endl;


    for(int i =2; i<=n; i++){
        cout <<1<< " " <<i<< " " <<(lab[1]^ lab[i]) <<endl;
    }
}



int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--) solve();
}