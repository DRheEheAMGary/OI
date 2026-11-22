/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
typedef unsigned long long uintl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=5e5+10;
constexpr intl inf=0x3f3f3f3f3f3f3f3f;
int n,m;
struct edge {
    int to;
    intl w;
    int nxt;
}e[N<<1];
int hd[N],ecnt=0;
void addedge (int u,int v,intl w) {
    e[++ecnt]={v,w,hd[u]},hd[u]=ecnt;
    e[++ecnt]={u,w,hd[v]},hd[v]=ecnt;
}
intl dis[N];
struct priority_node {
    int u;
    intl w;
    bool operator < (const priority_node& p) const {return w>p.w;}
};
inline intl get_next (intl x,intl a) {
    if ((x&a)==x) return x;
    uintl ux=x,ua=a;
    int b=63-__builtin_clzll(ux&~ua);
    uintl rem=(ua&~ux)&-(1ull<<(b+1));
    uintl low=rem&-rem;
    return (ux&~(low-1))|low;
}
bool vis[N];
signed main() {
    Cios;
    freopen("path.in","r",stdin);
    freopen("path.out","w",stdout);
    cin>>n>>m;
    for (int i=1;i<=m;i++) {
        int u,v;
        intl w;
        cin>>u>>v>>w;
        addedge(u,v,w);
    }
    memset(dis,0x3f,sizeof dis);
    dis[1]=1;
    priority_queue<priority_node> pq;
    pq.push({1,1});
    while (pq.size()) {
        auto [u,du]=pq.top();
        pq.pop();
        if (vis[u]) continue;
        vis[u]=1;
        for (intl i=hd[u],v=e[i].to,w=e[i].w;i;i=e[i].nxt,v=e[i].to,w=e[i].w) {
            if (v==n) continue;
            if (du<=w) {
                intl nxtd=get_next(du,w);
                if (nxtd<dis[v]) {
                    dis[v]=nxtd;
                    pq.push({(int)v,nxtd});
                }
            }
        }
    }
    intl maxres=-1,minres=inf;
    for (intl i=hd[n],v=e[i].to,w=e[i].w;i;i=e[i].nxt,v=e[i].to,w=e[i].w) {
        if (dis[v]<=w) minres=min(minres,get_next(dis[v],w)),maxres=max(maxres,w);
    }
    if (minres==inf) cout<<"-1 -1\n";
    else cout<<minres<<" "<<maxres<<"\n";
    return 0;
}

/*
g++ -g path.cpp -o path.exe -std=c++14 -O2 -static; echo "finish"; .\path.exe; rm path.exe
cd $work/ZhengRui/Competition/noip20/17/path && g++ path.cpp -o path -std=c++14 -O2 && echo "finish" && ./path && rm path
*/