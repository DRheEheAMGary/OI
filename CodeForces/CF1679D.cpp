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
int n,m;
intl k,a[N];
struct edge {
    int to,nxt;
}e[N<<1];
int hd[N],ecnt=0;
void addedge (int u,int v) {
    e[++ecnt]={v,hd[u]},hd[u]=ecnt;
}
int in[N];
bool check (int maxa) {
    int newn=0;
    for (int i=1;i<=n;i++) in[i]=0;
    for (int u=1;u<=n;u++) {
        if (a[u]>maxa) continue;
        newn++;
        for (int j=hd[u];j;j=e[j].nxt) {
            int v=e[j].to;
            if (a[v]<=maxa) in[v]++;
        }
    }
    queue <pair <int,int>> q;
    for (int u=1;u<=n;u++) {
        if (a[u]<=maxa&&in[u]==0) q.push({u,1}); 
    }
    int maxlen=0;
    int cntn=0;
    while (q.size()) {
        auto [u,dis]=q.front();q.pop();
        cntn++;
        maxlen=max(maxlen,dis);
        for (int i=hd[u];i;i=e[i].nxt) {
            int v=e[i].to;
            if (a[v]>maxa) continue;
            in[v]--;
            if (!in[v]) q.push({v,dis+1});
        }
    }
    if (cntn<newn) return 1;
    return maxlen>=k; 
}
signed main() {
    Cios;
    cin>>n>>m>>k;
    for (int i=1;i<=n;i++) cin>>a[i];
    for (int i=1;i<=m;i++) {
        int u,v;
        cin>>u>>v;
        addedge(u,v);
    }
    int l=0,r=1e9+10,res=-1;
    while (l<=r) {
        int mid=(l+r)>>1;
        if (check(mid)) r=mid-1,res=mid;
        else l=mid+1;
    }
    cout<<res<<"\n";
    return 0;
}