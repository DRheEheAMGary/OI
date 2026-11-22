/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=2e6+10;
constexpr intl inf=1ll<<60;
#ifdef CLANGD_
#define N 10
#endif
int n,m;
intl a,b;
int hd[N],to[N<<1],nxt[N<<1],ecnt;
int mhd[N],mto[N],mnxt[N],mcnt;
void addtree (int u,int v) {to[++ecnt]=v,nxt[ecnt]=hd[u],hd[u]=ecnt;}
void addline (int u,int v) {mto[++mcnt]=v,mnxt[mcnt]=mhd[u],mhd[u]=mcnt;}
int fa[N],stk[N];
intl dis[N];
bool vis[N];
int q0[N],qa[N],q2b[N];
int h0,t0,ha,ta,hb,tb;
void bfs () {
    int qh=1,qt=0;
    stk[++qt]=1,fa[1]=0;
    while (qh<=qt) {
        int u=stk[qh++];
        for (int i=hd[u];i;i=nxt[i]) {
            int v=to[i];
            if (v!=fa[u]) fa[v]=u,stk[++qt]=v;
        }
    }
}
signed main() {
    // freopen("subway.in","r",stdin);
    // freopen("subway.out","w",stdout);
    Cios;
    int T,S;
    cin>>T>>S;
    while (T--) {
        cin>>n>>m>>a>>b;
        ecnt=mcnt=0;
        for (int i=1;i<=n;i++) hd[i]=mhd[i]=0,dis[i]=inf,vis[i]=0;
        for (int i=1;i<n;i++) {
            int u,v;
            cin>>u>>v;
            addtree(u,v);
            addtree(v,u);
        }
        bfs();
        for (int i=1;i<=m;i++) {
            int u,v;
            cin>>u>>v;
            if (u!=v) addline(u,v);
        }
        dis[1]=0;
        h0=1,t0=0,ha=1,ta=0,hb=1,tb=0;
        q0[++t0]=1;
        while (h0<=t0||ha<=ta||hb<=tb) {
            pair<intl,int> minval={inf,-1};
            if (h0<=t0&&minval.first>dis[q0[h0]]) minval={dis[q0[h0]],1};
            if (ha<=ta&&minval.first>dis[qa[ha]]) minval={dis[qa[ha]],2};
            if (hb<=tb&&minval.first>dis[q2b[hb]]) minval={dis[q2b[hb]],3};
            int u=0;
            if (minval.second==1) u=q0[h0++];
            else if (minval.second==2) u=qa[ha++];
            else u=q2b[hb++];
            if (vis[u]) continue;
            vis[u]=1;
            if (fa[u]&&dis[u]<dis[fa[u]]) {
                dis[fa[u]]=dis[u];
                q0[++t0]=fa[u];
            }
            for (int i=hd[u];i;i=nxt[i]) {
                int v=to[i];
                if (v!=fa[u]&&dis[u]+a<dis[v]) {
                    dis[v]=dis[u]+a;
                    qa[++ta]=v;
                }
            }
            for (int i=mhd[u];i;i=mnxt[i]) {
                int v=mto[i];
                if (dis[u]+2*b<dis[v]) {
                    dis[v]=dis[u]+2*b;
                    q2b[++tb]=v;
                }
            }
        }
        for (int i=1;i<=n;i++) cout<<dis[i]<<" \n"[i==n];
    }
    return 0;
}