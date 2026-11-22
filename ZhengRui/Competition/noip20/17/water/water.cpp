/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=200010,mod=998244353;
constexpr intl inf=1ll<<60;
int n,a[N],b[N],La[N],Ra[N],Lb[N],Rb[N];
intl fac[N],ifac[N],F[N];
intl qpow (intl x,intl y) {
    intl res=1;
    while (y) {
        if (y&1) (res*=x)%=mod;
        (x*=x)%=mod;
        y>>=1;
    }
    return res;
}
inline intl C (int x,int y) {
    if (y<0||y>x) return 0;
    return fac[x]*ifac[y]%mod*ifac[x-y]%mod;
}
signed main() {
    Cios;
    // freopen("water.in","r",stdin);
    // freopen("water.out","w",stdout);
    cin>>n;
    for (int i=1;i<=n;i++) cin>>a[i];
    for (int i=1;i<=n;i++) cin>>b[i];
    sort(a+1,a+n+1,greater<int>());
    sort(b+1,b+n+1);
    fac[0]=1;
    for (int i=1;i<=n;i++) fac[i]=fac[i-1]*i%mod;
    ifac[n]=qpow(fac[n],mod-2);
    for (int i=n;i>=1;i--) ifac[i-1]=ifac[i]*i%mod;
    for (int i=1;i<=n;i++) La[i]=(i>1&&a[i]==a[i-1])?La[i-1]:i;
    for (int i=n;i>=1;i--) Ra[i]=(i<n&&a[i]==a[i+1])?Ra[i+1]:i;
    for (int i=1;i<=n;i++) Lb[i]=(i>1&&b[i]==b[i-1])?Lb[i-1]:i;
    for (int i=n;i>=1;i--) Rb[i]=(i<n&&b[i]==b[i+1])?Rb[i+1]:i;
    intl mx=0;
    for (int i=1;i<=n;i++) {
        F[i]=F[i-1]+a[i]-b[i];
        mx=max(mx,F[i]);
    }
    intl ans=0;
    if (mx==0) ans=(ans+fac[n])%mod;
    for (int k=1;k<=n;k++) {
        if (F[k]!=mx) continue;
        intl A=C(Ra[k]-La[k]+1,k-La[k]+1);
        intl B=C(Rb[k]-Lb[k]+1,k-Lb[k]+1);
        intl G=0;
        if (a[k]>b[k]) {
            G=fac[k];
        }
        else {
            int h=La[k]-1,l=Lb[k]-1;
            if (k-h<=l) G=fac[l]*ifac[h+l-k]%mod*fac[h]%mod;
        }
        ans=(ans+A*B%mod*G%mod*fac[n-k])%mod;
    }
    cout<<mx<<" "<<ans<<"\n";
    return 0;
}