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
#define sz(x) int((x).size()))

#endif

void solve(){
    int n,e,l;
    cin >>n>>e>>l;

    vector<pair<int,int>> edges;

    for(int i=0; i<e; i++){
        int u,v;
        cin >>u>>v;
        edges.push_back({u,v});
    }

    vector<int> color(n+1);

    for(int i=1; i<=n; i++){
        cin >>color[i];
    }

    int INF = 1e9;
    vector<vector<int>> dist(l+1, vector<int>(l+1, INF));

    for(int i=1; i<=l; i++){
        dist[i][i] = 0;
    }

    for(auto [u,v]: edges){
        int a = color[u];
        int b = color[v];

        dist[a][b] = 1;
        dist[b][a] = 1;
    }

    for(int k=1; k<=l; k++){
        for(int i=1; i<=l; i++){
            for(int j=1; j<=l; j++){
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    int q;
    cin >>q;

    while(q--){
        int v,cnt;
        cin >>v>>cnt;

        int start = color[v];
        int ans = INF;

        for(int i=0; i<cnt; i++){
            int x;
            cin >>x;
            ans = min(ans, dist[start][x]);
        }

        if(ans == INF) cout <<-1<<endl;
        else cout <<ans<<endl;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
}