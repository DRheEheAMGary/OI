/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=1e6+10;
int n,p;
intl pw[N],g[N],suf[N];
inline intl sum (intl x) { return x*(x+1)/2; }
signed main() {
    freopen("history.in","r",stdin);
    freopen("history.out","w",stdout);
    Cios;
    cin>>n>>p;
    pw[0]=1%p;
    for (int i=1;i<=n;i++) pw[i]=2*pw[i-1]%p;
    g[n]=1%p;
    suf[n]=g[n];
    int r=n;
    for (int x=n-1;x>=1;x--) {
        while (sum(r)>2*sum(x)) r--;
        g[x]=((r==n)+suf[x+1]-suf[r+1]+p)%p;
        suf[x]=(suf[x+1]+g[x])%p;
    }
    int k=0;
    for (int i=1;i<=n;i++) {
        while (k+1<i&&2*sum(k+1)<sum(i)) k++;
        int ans=(pw[k+(i==n)]*g[i])%p;
        cout<<ans<<" \n"[i==n];
    }
    return 0;
}

/*
g++ -g history.cpp -o history.exe -std=c++14 -O2 -static; echo "finish"; .\history.exe; rm history.exe
cd $work/ZhengRui/Competition/noip20/18/history && g++ history.cpp -o history -std=c++14 -O2 && echo "finish" && ./history 1>history.out <history1.in && rm history
*/