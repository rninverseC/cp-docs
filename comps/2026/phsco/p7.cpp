#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
    int l,n;
    ll z;
    cin>>l>>n>>z;
    ll ans=LLONG_MAX;
    for(int mask = 0; mask<(1<<(l-1)); mask++){
        int cnt=0;
        for(int i = 0; i<l-1; i++){
            if(mask & (1<<i)){
                cnt++;
            }
        }
        if(cnt!=n) continue;
        ll v=z;
        ll y=0, p=1, c=0;
        for(int i = 0; i<l; i++){
            int d=v%10;
            v/=10;
            int nc= (mask>>i)&1;
            int s=d+10*nc-c;
            int yd=max(0, s);
            if(yd > 9 || s-yd > 9){
                y=LLONG_MAX;
                continue;
            }
            y+=yd*p;
            p*=10;
            c=nc;
        }
        ans=min(ans, y);
    }
    if(ans==LLONG_MAX || ans>z/2){
        cout<<-1<<endl;
    }
    else cout<<z-ans<<" "<<ans<<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--) solve();
}