/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=35,M=105,mod=998244353;
intl n,m,k,v[M];
/*
dp[i][j][l][p]:
确定了S的第[0,i-1]位，填充了[1,j]的a数组，已经使用l个1，向第i位进位p。
考虑dp[i][j][l][p]向高位转移：
枚举选择v[i]共0<=t<=n-j次
dp[i+1][j+t][l+(t+p)%2][(t+p)/2]+=dp[i][j][l][p]*v[i]^t*C(n-j,t);
*/
intl dp[M][N][N][N];
intl fr[M],ifr[M];
intl qpow (intl a,intl b) {
    intl res=1;
    while (b) {
        if (b&1) (res*=a)%=mod;
        (a*=a)%=mod;
        b>>=1;
    }
    return res;
}
inline intl C (intl n,intl m) {
    if (n<m||m<0||n<0) return 0;
    return fr[n]*ifr[m]%mod*ifr[n-m]%mod;
}
signed main() {
    Cios;
    cin>>n>>m>>k;
    for (int i=0;i<=m;i++) cin>>v[i];
    fr[0]=1;
    for (int i=1;i<M;i++) fr[i]=fr[i-1]*i%mod;
    ifr[M-1]=qpow(fr[M-1],mod-2);
    for (int i=M-2;i>=0;i--) ifr[i]=ifr[i+1]*(i+1)%mod;
    dp[0][0][0][0]=1;
    for (int i=0;i<=m;i++) {
        for (int j=0;j<=n;j++) {
            for (int l=0;l<=k;l++) {
                for (int p=0;p<=n>>1;p++) {
                    for (int t=0;t<=n-j;t++) (dp[i+1][j+t][l+(t+p)%2][(t+p)/2]+=dp[i][j][l][p]*qpow(v[i],t)%mod*C(n-j,t)%mod)%=mod;
                }
            }
        }
    }
    intl res=0;
    for (int l=0;l<=k;l++) {
        for (int p=0;p<=n>>1;p++) {
            if (l+__builtin_popcount(p)<=k) (res+=dp[m+1][n][l][p])%=mod;
        }
    }
    cout<<res<<"\n";
    return 0;
}