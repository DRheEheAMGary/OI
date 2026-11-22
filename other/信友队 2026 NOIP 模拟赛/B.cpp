/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=5e5+10;
int n,a[N];
intl dp[N];
signed main() {
    Cios;
    freopen("ends.in","r",stdin);
    freopen("ends.out","w",stdout);
    cin>>n;
    for (int i=1;i<=n;i++) cin>>a[i],dp[i]=a[i];
    int lmax=min(n,30);
    for (int len=2;len<=lmax;len++) {
        intl w=1ll<<(len-1);
        for (int l=1;l<=n-len+1;l++) {
            int r=l+len-1;
            dp[l]=max(min(w*a[l],dp[l+1]),min(w*a[r],dp[l]));
        }
    }
    intl res=0;
    for (int i=1;i<=n-lmax+1;i++) res=max(res,dp[i]);
    cout<<min(res,1ll<<lmax)<<"\n";
    return 0;
}