#include <iostream>
#include <vector>
#include <cmath>
using namespace std;


int find(vector<int>& nxt, int cur){
    while(nxt[cur] != cur){
        nxt[cur] = nxt[nxt[cur]];
        cur = nxt[cur];
    }
    return cur;
}


void solve(){
    int n, m, q; cin>>n>>m>>q;
    vector<int> r(q), c(q), p(q);
    for(int i = 0; i < q; i++){
        cin >> r[i] >> c[i] >> p[i];
    }
    vector<int> ans(n * m), nxt(n * (m + 1));
    for(int i=0; i < n *(m+1); i++){
        nxt[i] = i;
    }
    for(int i = q-1; i >= 0; i--){
        for(int row = r[i] -p[i]; row <= r[i] + p[i]; row++){
            int d = row - r[i];
            int rem = p[i] * p[i] - d * d;
            int w = sqrt(rem);
            while((w + 1) * (w + 1) <= rem) w++;
            while(w * w > rem) w--;
            int base = row * (m + 1);
            int cur = find(nxt, base + c[i] - w);
            int end = base + c[i] + w;
            while(cur <= end){
                int col = cur - base;
                int x = col - c[i];
                ans[row * m + col] = rem - x * x + 1;
                nxt[cur] = find(nxt, cur + 1);
                cur = nxt[cur];
            }
        }
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(j > 0) cout << ' ';
            cout << ans[i * m + j];
        }
        cout << endl;
    }
}
//process reverse order
//how to skip?

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while(t--) solve();
}