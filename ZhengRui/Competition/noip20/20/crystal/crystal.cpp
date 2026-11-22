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
intl a[N],b[N],d[N];
signed main() {
    Cios;
    freopen("crystal.in","r",stdin);
    freopen("crystal.out","w",stdout);
    int T,S;
    cin>>T>>S;
    while (T--) {
        cin>>n;
        for (int i=1;i<=n;i++) cin>>a[i];
        for (int i=1;i<=n;i++) cin>>b[i];
        a[n+1]=b[n+1]=0;
        for (int i=n;i>=1;i--) {
            a[i]+=a[i+1],b[i]+=b[i+1];
            d[i]=b[i]-a[i];
        }
        intl d1=d[1];
        d[0]=0;
        sort(d,d+n+1);
        intl x=max({0ll,d1,d[n/2]}),res=0;
        for (int i=0;i<=n;i++) res+=abs(d[i]-x);
        cout<<res<<"\n";
    } 
    return 0;
}

/*
g++ -g crystal.cpp -o crystal.exe -std=c++14 -O2 -static; echo "finish"; .\crystal.exe; rm crystal.exe
cd $work/ZhengRui/Competition/noip20/20/crystal && g++ crystal.cpp -o crystal -std=c++14 -O2 && echo "finish" && ./crystal && rm crystal
*/
