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
struct edge {
    int to,nxt;
}e[N<<1];
int hd[N],ecnt=0;
inline void addedge (int u,int v) {
    e[++ecnt]={v,hd[u]},hd[u]=ecnt;
    e[++ecnt]={u,hd[v]},hd[v]=ecnt;
}
int sz[N],dp[N];
void dfs (int u,int fa) {
    sz[u]=1;
    for (int i=hd[u];i;i=e[i].nxt) {
        int v=e[i].to;
        if (v==fa) continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
    pair <int,int> rmax={-1,-1};
    for (int i=hd[u];i;i=e[i].nxt) {
        int v=e[i].to;
        if (v==fa) continue;
        if (sz[v]>(sz[u]-1)/2) {
            rmax={sz[v],dp[v]};
            break;
        }
    }
    auto [szv,dpv]=rmax;
    if (szv!=-1) dp[u]=min((sz[u]-1)/2,dpv+(sz[u]-1-szv));
    else dp[u]=(sz[u]-1)/2;
}
signed main() {
    Cios;
    int T;
    cin>>T;
    while (T--) {
        cin>>n;
        ecnt=0;
        for (int i=2;i<=n;i++) {
            int p;
            cin>>p;
            addedge(i,p);
        }
        dfs(1,0);
        cout<<dp[1]<<"\n";
        for (int i=1;i<=n;i++) hd[i]=sz[i]=dp[i]=0;
    }
    return 0;
}