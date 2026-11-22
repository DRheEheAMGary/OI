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
constexpr intl inf=1ll<<60;
int n,a[N];
int fa[N],bl[N],br[N],mina[N],sz[N];
bool vis[N];
struct pqnode {
    int val,l,r;
    bool operator < (const pqnode &p) const {return val<p.val;}
};
struct node {
    int a,id;
    bool operator < (const node &p) const {return a<p.a;}
}b[N];
int find (int x) {
    if (x==fa[x]) return x;
    return fa[x]=find(fa[x]);
}
void merge (int u,int v) {
    u=find(u),v=find(v);
    if (u==v) return;
    if (sz[u]<sz[v]) swap(u,v);
    fa[v]=u;
    sz[u]+=sz[v];
    bl[u]=min(bl[u],bl[v]);
    br[u]=max(br[u],br[v]);
    mina[u]=min(mina[u],mina[v]);
}
signed main() {
    Cios;
    int T;
    cin>>T;
    while (T--) {
        cin>>n;
        int maxa=-1;
        for (int i=1;i<=n;i++) cin>>a[i],b[i]={a[i],i},maxa=max(maxa,a[i]);
        for (int i=1;i<=n;i++) fa[i]=bl[i]=br[i]=i,mina[i]=a[i],sz[i]=1,vis[i]=0;
        sort(b+1,b+1+n);
        if (n==1) {cout<<a[1]<<"\n";continue;}
        priority_queue<pqnode> pq;
        intl res=inf;
        int bck=n-1;
        for (int i=1,j;i<=n;i=j) {
            j=i;
            int na=b[j].a;
            while (j<=n&&b[j].a==na) {
                int id=b[j].id;
                vis[id]=1;
                if (id>1) {
                    if (vis[id-1]) merge(id,id-1);
                    else bck--;
                }
                if (id<n) {
                    if (vis[id+1]) merge(id,id+1);
                    else bck--;
                }
                int rt=find(id);
                if (bl[rt]>1&&br[rt]<n&&((br[rt]-bl[rt]+1)&1)==0) pq.push({mina[rt],bl[rt],br[rt]});
                j++;
            }
            if (!bck) {
                intl c3=0;
                while (pq.size()) {
                    auto [val,l,r]=pq.top();
                    int rt=find(l);
                    if (bl[rt]==l&&br[rt]==r) {
                        c3=val;
                        break;
                    }
                    pq.pop();
                }
                res=min(res,c3+maxa+na);
            }
        }
        cout<<res<<"\n";
    }
    return 0;
}