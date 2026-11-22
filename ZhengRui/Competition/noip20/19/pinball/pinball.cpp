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
constexpr intl inf=1ll<<60;
int n,q,l,r;
intl m,s,w;
string a;
signed main() {
    // freopen("pinball.in","r",stdin);
    // freopen("pinball.out","w",stdout);
    Cios;
    cin>>n>>q>>a;
    a=" "+a;
    m=n+1,l=1,r=n;
    for (int i=1;i<=n;i++) if (a[i]=='>') s++,w+=i;
    while (q--) {
        intl x,k;
        cin>>x>>k;
        intl res=(s+k*x)/m,ns=(s+k*x)%m,nw=w;
        if (l<=r&&(res==0||res==k)) {
            if (res==0) {
                intl rem=k*x;
                while (rem>0&&l<=r) {
                    if (a[l]=='<') a[l]='>',nw+=l,rem--;
                    l++;
                }
            }
            else {
                intl rem=k*(m-x);
                while (rem>0&&l<=r) {
                    if (a[r]=='>') a[r]='<',nw-=r,rem--;
                    r--;
                }
            }
            if (l>r) nw=ns*(ns+1)/2;
        }
        else {
            l=r+1;
            nw=ns*(ns+1)/2;
        }
        intl ans=res*m*m-k*x*x+2*(nw-w);
        cout<<ans<<"\n";
        s=ns,w=nw;
    }
    return 0;
}

/*
g++ -g pinball.cpp -o pinball.exe -std=c++14 -O2 -static; echo "finish"; .\pinball.exe; rm pinball.exe
cd $work && g++ pinball.cpp -o pinball -std=c++14 -O2 && echo "finish" && ./pinball && rm pinball
*/