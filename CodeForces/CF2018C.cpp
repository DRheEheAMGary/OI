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
struct edge {
    int to,nxt;
}e[N<<1];
int hd[N],ecnt=0;
inline void addedge (int u,int v) {
    e[++ecnt]={v,hd[u]},hd[u]=ecnt;
    e[++ecnt]={u,hd[v]},hd[v]=ecnt;
}
int n;
int dep[N],maxd[N];
void dfs (int u,int fa) {
    dep[u]=dep[fa]+1;
    maxd[u]=dep[u];
    for (int i=hd[u];i;i=e[i].nxt) {
        int v=e[i].to;
        if (v==fa) continue;
        dfs(v,u);
        maxd[u]=max(maxd[u],maxd[v]);
    }
}
int di[N];
signed main() {
    Cios;
    int T;
    cin>>T;
    while (T--) {
        cin>>n;
        ecnt=0;
        for (int i=0;i<=n;i++) hd[i]=di[i]=0;
        for (int i=1;i<n;i++) {
            int u,v;
            cin>>u>>v;
            addedge(u,v);
        }
        dep[0]=0;
        dfs(1,0);
        int res=0;
        for (int i=1;i<=n;i++) di[dep[i]]++,di[maxd[i]+1]--;
        for (int i=1;i<=n;i++) di[i]+=di[i-1],res=max(res,di[i]);
        cout<<n-res<<"\n";
    }
    return 0;
}