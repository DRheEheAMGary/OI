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
#ifdef CLANGD_
#define N 10
#endif
constexpr intl inf=1ll<<60;
int n,m;
intl d[N];
struct student {
    int x,y;
    intl w;
}st[N];
vector <int> g[N];
int vis[N],id[N];
signed main() {
    Cios;
    freopen("exam.in","r",stdin);
    freopen("exam.out","w",stdout);
    int T;
    cin>>T;
    while (T--) {
        cin>>n>>m;
        for (int i=1;i<=n;i++) {
            int x,y;
            intl w;
            cin>>x>>y>>w;
            if (x>y) swap(x,y);
            st[i]={x,y,w};
            d[x]+=w;
            d[y]+=w;
        }
        intl res=inf;
        sort (st+1,st+1+n,[](const student &a,const student &b)->bool {
            if (a.x!=b.x) return a.x<b.x;
            return a.y<b.y;
        });
        for (int i=1;i<=n;) {
            intl w=0;
            int x=st[i].x,y=st[i].y;
            while (i<=n&&st[i].x==x&&st[i].y==y) w+=st[i].w,i++;
            res=min(res,d[x]+d[y]-w);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        for (int i=1;i<=m;i++) id[i]=i;
        sort(id+1,id+1+m,[](const int &a,const int &b) {return d[a]<d[b];});
        for (int u=1;u<=m;u++) {
            vis[u]=u;
            for (int v:g[u]) vis[v]=u;
            for (int i=1;i<=m;i++) {
                int v=id[i];
                if (vis[v]!=u) {
                    res=min(res,d[u]+d[v]);
                    break;
                }
            }
        }
        cout<<res<<"\n";
        for (int i=1;i<=max(n,m);i++) vis[i]=d[i]=0,g[i].clear();
    }
    return 0;
}

/*
g++ -g exam.cpp -o exam.exe -std=c++14 -O2 -static; echo "finish"; .\exam.exe; rm exam.exe
cd $work/ZhengRui/Competition/noipx10/9/exam && g++ exam.cpp -o exam -std=c++14 -O2 && echo "finish" && ./exam && rm exam
*/