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
int n;
intl p[N],d[N],pre[N*2];
int dt[N*2];
signed main() {
    Cios;
    // freopen("opening.in","r",stdin);
    // freopen("opening.out","w",stdout);
    cin>>n;
    for (int i=1;i<=n;i++) cin>>p[i];
    for (int i=1;i<=n;i++) cin>>d[i];
    for (int i=1;i<=2*n;i++) {
        pre[i]=pre[i-1]+p[(i-1)%n+1];
    }
    for (int i=1;i<=n;i++) {
        intl lim=pre[i+n]-d[i];
        int idx=lower_bound(pre+i,pre+i+n,lim)-pre;
        if (idx<i+n) {
            dt[idx+1]++;
            dt[i+n+1]--;
        }
    }
    for (int i=1;i<=2*n;i++) dt[i]+=dt[i-1];
    int ans=-1,pos=1;
    for (int s=1;s<=n;s++) {
        int cur=dt[s]+dt[s+n];
        if (cur>ans) {
            ans=cur;
            pos=s;
        }
    }
    cout<<ans<<" "<<pos<<'\n';
    return 0;
}


/*
g++ -g opening.cpp -o opening.exe -std=c++14 -O2 -static; echo "finish"; .\opening.exe; rm opening.exe
cd $work && g++ opening.cpp -o opening -std=c++14 -O2 && echo "finish" && ./opening && rm opening
*/