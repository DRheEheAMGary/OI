/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=705,mod=998244353;
int n;
intl dis[N][N],d[N];
signed main() {
    Cios;
    // freopen("arrival.in","r",stdin);
    // freopen("arrival.out","w",stdout);
    cin>>n;
    for (int i=1;i<=n;i++) cin>>d[i];
    memset(dis,0x3f,sizeof dis);
    for (int i=1;i<n;i++) {
        int u,v;
        intl w;
        cin>>u>>v>>w;
        dis[u][v]=w;
        dis[v][u]=w;
    }
    for (int i=1;i<=n;i++) dis[i][i]=0;
    for (int k=1;k<=n;k++) {
        for (int i=1;i<=n;i++) {
            for (int j=1;j<=n;j++) dis[i][j]=min(dis[i][j],dis[i][k]+dis[k][j]);
        }
    }
    vector <int> p;
    for (int i=1;i<=n;i++) p.push_back(i);
    intl res=0;
    do {
        intl nowd=0;
        bool flag=1;
        for (int i=0;i<n;i++) {
            for (int j=0;j<=i;j++) nowd=max(nowd,dis[p[i]][p[j]]);
            flag&=(nowd<=d[i+1]);
        }
        if (flag) (++res)%=mod;
    }while(next_permutation(p.begin(),p.end()));
    cout<<res<<"\n";
    return 0;
}

/*
g++ -g arrival.cpp -o arrival.exe -std=c++14 -O2 -static; echo "finish"; .\arrival.exe; rm arrival.exe
cd $work && g++ arrival.cpp -o arrival -std=c++14 -O2 && echo "finish" && ./arrival && rm arrival
*/