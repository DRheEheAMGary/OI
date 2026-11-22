/*---------------------
by dRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=2e5+10;
constexpr intl inf=1ll<<60;
struct item {
    int l,r;
}a[N];
int n,d,premax[N],sufmin[N];
signed main() {
    freopen("dates.in","r",stdin);
    freopen("dates.out","w",stdout);
    Cios;
    cin>>n>>d;
    for (int i=1;i<=n;i++) cin>>a[i].l>>a[i].r;
    sort(a+1,a+n+1,[](const item& x,const item& y) { return x.l<y.l; });
    premax[0]=0;
    for (int i=1;i<=n;i++) premax[i]=max(premax[i-1],a[i].r);
    sufmin[n+1]=d;
    for (int i=n;i>=1;i--) sufmin[i]=min(sufmin[i+1],a[i].r);
    int rmin=sufmin[1];
    a[0].l=1;
    a[n+1].l=rmin+1;
    intl ans=0;
    for (int k=0;k<=n;k++) {
        intl xl=a[k].l,xr=min(rmin,a[k+1].l-1);
        if (xl>xr) continue;
        intl L=premax[k]+1ll,R=sufmin[k+1];
        if (k<n) L=max(L,1ll*a[n].l);
        if (L<=R) ans+=(xr-xl+1)*(R-L+1);
    }
    cout<<ans<<"\n";
    return 0;
}
