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
struct edge {
    int u,v,w;
    bool operator < (const edge & p) const {return w<p.w;}
};
vector <edge> es;
int fa[N],sz[N];
int find (int x) {
    if (x==fa[x]) return x;
    return fa[x]=find(fa[x]);
}
intl merge (int u,int v) {
    u=find(u);
    v=find(v);
    if (u==v) return 0;
    intl res=(intl)sz[u]*sz[v];
    if (sz[u]<sz[v]) swap(u,v);
    fa[v]=u;
    sz[u]+=sz[v];
    return res;
}
intl res[N];
signed main() {
    Cios;
    cin>>n>>m;
    for (int i=1;i<=n;i++) fa[i]=i,sz[i]=1;
    for (int i=1;i<n;i++) {
        int u,v,w;
        cin>>u>>v>>w;
        es.push_back({u,v,w});
    }
    sort(es.begin(),es.end());
    intl cur=0;
    for (int i=0;i<n-1;i++) {
        auto [u,v,w]=es[i];
        intl nw=merge(u,v);
        cur+=nw;
        res[i]=cur;
    }
    while (m--) {
        intl q;
        cin>>q;
        int l=0,r=n-2,ri=-1;
        while (l<=r) {
            int mid=(l+r)>>1;
            if (es[mid].w<=q) l=mid+1,ri=mid;
            else r=mid-1;
        }
        cout<<(ri==-1?0:res[ri])<<" ";
    }
    return 0;
}