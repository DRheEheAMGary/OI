/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=1e4+10,mod=998244353;
int n;
string s;
intl dp[N],curdp[N];
signed main() {
    Cios;
    cin>>n;
    cin>>s;
    s=" "+s;
    for (int i=0;i<=n;i++) dp[i]=1;
    for (int i=1;i<=n;i++) {
        memset(curdp,0,sizeof curdp);
        curdp[0]=1;
        for (int j=1;j<=n;j++) {
            curdp[j]=((curdp[j-1]+dp[j]-(s[i]!=s[j])*dp[j-1])%mod+mod)%mod;
        }
        memcpy(dp,curdp,sizeof dp);
    }
    cout<<(dp[n]-1+mod)%mod<<"\n";
     return 0;
}
