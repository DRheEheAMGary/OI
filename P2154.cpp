/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=1e5+10;
constexpr intl inf=1ll<<60,mod=1ll<<31;
struct node { int x,y; }p[N];
int n,m,w,k,ux,uy,xs[N],ys[N],col[N],row[N],lcnt[N],rcnt[N];
intl C[N][11],rval[N];
class Fenwick {
    intl tr[N];
    int lim;
    inline int lowbit (int x) {return x&-x;}
    public:
    inline void init (int n) {lim=n;}
    void add (int p,intl v) {
        while (p<=lim) {
            tr[p]+=v;
            p+=lowbit(p);
        }
    }
    intl query (int p) {
        intl res=0;
        while (p) {
            res+=tr[p];
            p-=lowbit(p);
        }
        return res;
    }
}bit;
signed main() {
    Cios;
    cin>>n>>m>>w;
    for (int i=1;i<=w;i++) {
        cin>>p[i].x>>p[i].y;
        xs[i]=p[i].x,ys[i]=p[i].y;
    }
    cin>>k;
    sort(xs+1,xs+1+w);
    ux=unique(xs+1,xs+1+w)-xs-1;
    sort(ys+1,ys+1+w);
    uy=unique(ys+1,ys+1+w)-ys-1;
    for (int i=1;i<=w;i++) {
        p[i].x=lower_bound(xs+1,xs+1+ux,p[i].x)-xs;
        p[i].y=lower_bound(ys+1,ys+1+uy,p[i].y)-ys;
        col[p[i].x]++,row[p[i].y]++;
    }
    for (int i=1;i<=uy;i++) rcnt[i]=row[i];
    for (int i=0;i<=w;i++) {
        C[i][0]=1;
        for (int j=1;j<=min(i,k);j++) C[i][j]=(C[i-1][j-1]+C[i-1][j])%mod;
    }
    sort(p+1,p+1+w,[](const node& a,const node& b){ return a.x!=b.x?a.x<b.x:a.y<b.y; });
    bit.init(uy);
    intl ans=0;
    int d=0;
    for (int i=1;i<=w;i++) {
        if (i==1||p[i].x!=p[i-1].x) d=1;
        else {
            if (p[i].y-1>p[i-1].y) {
                intl rsum=(bit.query(p[i].y-1)-bit.query(p[i-1].y)+mod)%mod;
                int u=col[p[i].x]-d;
                ans=(ans+C[d][k]*C[u][k]%mod*rsum)%mod;
            }
            d++;
        }
        int cy=p[i].y;
        lcnt[cy]++,rcnt[cy]--;
        intl nv=C[lcnt[cy]][k]*C[rcnt[cy]][k]%mod;
        intl delta=(nv-rval[cy]+mod)%mod;
        rval[cy]=nv;
        bit.add(cy,delta);
    }
    cout<<ans<<"\n";
    return 0;
}