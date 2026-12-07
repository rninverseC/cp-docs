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

    vector<int> type(n+1);
    for(int i=1; i<=n; i++){
        cin >>type[i];
    }
    vector<vector<int>> graph(n+1);
    for(int i=0; i<m; i++){
        int u,v;
        cin >>u>>v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    vector<int> cnt(n+1, 0), bad(n+1, 0), alive(n+1, 1);

    for(int i=1; i<=n; i++){
        if(type[i] !=1) continue;

        for(int v: graph[i]){
            if(type[v] == 2) cnt[i]++;
        }
    }

    for(int i=1; i<=n; i++){
        for(int v: graph[i]){
            if(type[v]!=1) continue;

            if(type[i]==1 && cnt[v] >0) bad[i]++;
            if(type[i]==2 && cnt[v]>1) bad[i]++;
        }
    }

    queue<int> q;
    for(int i=1; i<=n; i++){
        if(bad[i] == 0) q.push(i);
    }

    vector<int> ans;
    auto add = [&](int x){
        if(alive[x] && bad[x] == 0) q.push(x);
    };

    while(!q.empty()){
        int u=q.front();
        q.pop();
        if(!alive[u] || bad[u]) continue;

        alive[u] = 0;
        ans.push_back(u);
        if(type[u]==1){
            if(cnt[u]>= 2){
                for(int v: graph[u]){
                    if(alive[v] &&type[v] == 2){
                        bad[v]--;
                        add(v);
                    }
                }
            }

            if(cnt[u] >= 1){
                for(int v: graph[u]){
                    if(alive[v] && type[v] == 1){
                        bad[v]--;
                        add(v);
                    }
                }
            }
        }
        else{
            for(int s: graph[u]){
                if(!alive[s] || type[s] != 1) continue;

                int old = cnt[s];
                cnt[s]--;
                if(old == 2){
                    for(int v: graph[s]){
                        if(alive[v] && type[v] == 2){
                            bad[v]--;
                            add(v);
                        }
                    }
                }

                if(old==1){
                    for(int v: graph[s]){
                        if(alive[v] && type[v] == 1){
                            bad[v]--;
                            add(v);
                        }
                    }
                }
            }
        }
    }

    if(sz(ans) != n){
        cout <<-1<<endl;
        return;
    }

    for(int x: ans){
        cout <<x<< " ";
    }
    cout <<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--) solve();
}