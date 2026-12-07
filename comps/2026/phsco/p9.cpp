#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Seg{
    ll a,b;
};

bool solve(){
    //guess the mid then find the updated mid ig
    //binary
    ll n, q;
    cin>>n>>q;
    vector<Seg> v={{1,n}};
    ll d=1, m=n;
    for(int i = 0; i<q; i++){
        ll lo=1, hi=n;
        ll need=(m+1)/2;
        while(lo<hi){
            ll mid=(lo+hi)/2;
            ll cnt=0;
            for(auto [a,b]:v){
                if(mid>=a){
                    cnt+=(min(mid,b)-a)/d+1;
                }
            }
            if(cnt>=need) hi=mid;
            else lo=mid+1;
        }
        ll k=lo;
        cout<<"? "<<k<<endl;
        int r;
        if(!(cin>>r)) return false;
        if(r==0) return true;
        if(r!=-1 && r!=1) return false;

        vector<Seg> next;
        ll nm=0;
        for(auto [a,b]:v){
            ll first=a, last=b;
            if(r==1){
                if(a>=k) continue;
                last=a+(min(b,k-1)-a)/d*d;
            }
            else{
                if(b<=k) continue;
                if(a<=k) first=a+((k-a)/d+1)*d;
            }
            ll cnt=(last-first)/d+1;
            nm+=cnt;
            ll left=0;
            if(first<=n/2){
                left=(min(last,n/2)-first)/d+1;
            }
            if(left>0){
                ll end=first+(left-1)*d;
                next.push_back({2*first,2*end});
            }
            if(left<cnt){
                ll start=first+left*d;
                next.push_back({2*start-n,2*last-n});
            }
        }
        v=next;
        d*=2;
        m=nm;
    }
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--) if(!solve()){
        return 0;
    }
}