/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=2e5+10;
int __t,n,q,a[N];
intl r[N],bas[N],low[N],pref[N];
signed main() {
    Cios;
    // freopen("sociology.in","r",stdin);
    // freopen("sociology.out","w",stdout);
    cin>>__t>>n>>q;
    for (int i=1;i<=n;i++) cin>>a[i];
    for (int i=1;i<=n;i++) {
        intl len=bas[i-1]+a[i]+1;
        r[i]=len&1;
        bas[i]=len>>1;
        pref[i]=pref[i-1]+r[i];
    }
    for (int i=n;i>=1;i--) low[i]=((low[i+1]<<1)|r[i])&((1<<30)-1);
    // for (int i=1;i<=n;i++) cout<<bas[i]<<" "<<r[i]<<" "<<low[i]<<"\n";
    while (q--) {
        int x,y;
        cin>>x>>y;
        int k=upper_bound(a+1,a+1+n,x)-a,m=n-y+1;
        if (m<k) {
            cout<<0<<"\n";
            continue;
        }
        int len=m-k+1;
        intl dta=x-bas[k-1],bm=bas[m];
        if (len<=30) bm+=((dta+(low[k]&((1ll<<len)-1)))>>len);
        else if ((pref[m]-pref[k+29]==len-30)&&(dta+low[k]>=(1ll<<30))) bm++;
        cout<<bm-x<<"\n";
    }
    return 0;
}

/*
g++ -g sociology.cpp -o sociology.exe -std=c++14 -O2 -static; echo "finish"; .\sociology.exe; rm sociology.exe
cd $work/ZhengRui/Competition/noip20/18/sociology && g++ sociology.cpp -o sociology -std=c++14 -O2 && echo "finish" && ./sociology && rm sociology
*/