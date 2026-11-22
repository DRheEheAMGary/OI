/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=2e5+10,lN=20;
int n;
struct edge {
    int to;
    intl a,b;
    int nxt;
}e[N<<1];
int hd[N],ecnt=0;
inline void addedge (int u,int v,intl a,intl b) {
    e[++ecnt]={v,a,b,hd[u]},hd[u]=ecnt;
    e[++ecnt]={u,a,b,hd[v]},hd[v]=ecnt;
}
intl disa[N],sufb[N],dep[N];
int fa[N][lN];
void dfs (int u,int f) {
    fa[u][0]=f;
    for (int i=1;i<=18;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
    for (int i=hd[u];i;i=e[i].nxt) {
        int v=e[i].to;
        if (v==f) continue;
        disa[v]=disa[u]+e[i].a;
        sufb[v]=sufb[u]+e[i].b;
        dep[v]=dep[u]+1;
        dfs(v,u);
    }
}
signed main() {
    Cios;
    int T;
    cin>>T;
    while (T--) {
        cin>>n;
        ecnt=0;
        for (int i=2;i<=n;i++) {
            int p,a,b;
            cin>>p>>a>>b;
            addedge(p,i,a,b);
        }
        dfs(1,0);
        for (int u=2;u<=n;u++) {
            int cur=u;
            for (int j=18;j>=0;j--) {
                if (sufb[fa[cur][j]]>disa[u]) cur=fa[cur][j];
            }
            if (sufb[u]>disa[u]) cur=fa[cur][0];
            cout<<dep[cur]<<" \n"[u==n];
        }
        for (int i=1;i<=n;i++) {
            hd[i]=disa[i]=sufb[i]=dep[i]=0;
            for (int j=0;j<=18;j++) fa[i][j]=0;
        }
    }
    return 0;
}