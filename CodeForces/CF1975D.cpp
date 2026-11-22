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
int n,a,b;
struct edge {
    int to,nxt;
}e[N<<1];
int hd[N],ecnt;
inline void addedge (int u,int v) {
    e[++ecnt]={v,hd[u]},hd[u]=ecnt;
    e[++ecnt]={u,hd[v]},hd[v]=ecnt;
}
int dep[N],f[N];
void dfs (int u,int fa) {
    dep[u]=dep[fa]+1;
    f[u]=fa;
    for (int i=hd[u];i;i=e[i].nxt) {
        int v=e[i].to;
        if (v==fa) continue;
        dfs(v,u);
    }
}
signed main() {
    Cios;
    int T;
    cin>>T;
    dep[0]=-1;
    while (T--) {
        cin>>n>>a>>b;
        for (int i=1;i<=n;i++) hd[i]=0;
        ecnt=0;
        for (int i=1;i<n;i++) {
            int u,v;
            cin>>u>>v;
            addedge(u,v);
        }
        dfs(b,0);
        int d=dep[a];
        int x=a;
        for (int i=1;i<=d/2;i++) x=f[x];
        dfs(x,0);
        int maxlen=-1;
        for (int i=1;i<=n;i++) maxlen=max(maxlen,dep[i]);
        cout<<(d+1)/2+2*n-2-maxlen<<"\n";
    }
    return 0;
}