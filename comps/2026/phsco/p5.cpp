#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
    int L,n;
    ll z;
    cin>>L>>n>>z;

    const ll INF = 1e18;
    ll dp[10][2],ndp[10][2];
    fill(&dp[0][0],&dp[0][0]+20,INF);
    dp[0][0]=0;

    ll place=1;
    ll temp=z;

    for(int i=0;i<L;i++){
        int digit=temp%10;
        temp/=10;
        fill(&ndp[0][0],&ndp[0][0]+20,INF);

        for(int count=0;count<=n;count++){
            for(int carry=0;carry<=1;carry++){
                if(dp[count][carry]==INF) continue;

                for(int y=0;y<=9;y++){
                    for(int x=0;x<=9;x++){
                        int sum=x+y+carry;
                        if(sum%10!=digit) continue;

                        int next=sum/10;
                        if(count+next>n) continue;

                        ndp[count+next][next]=min(
                            ndp[count+next][next],
                            dp[count][carry]+y*place
                        );
                    }
                }
            }
        }

        copy(&ndp[0][0],&ndp[0][0]+20,&dp[0][0]);
        place*=10;
    }

    ll y=dp[n][0];
    if(y==INF || y>z/2) cout<<-1<<endl;
    else cout<<z-y<<" "<<y<<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin>>t;
    while(t--) solve();
}