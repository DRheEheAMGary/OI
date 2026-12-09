/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=205,K=3005,sqK=60;
int n,k,s[N];
/*
dp[j][k][c][0/1]：
与s匹配长度为j，已有k个子串字典序严格小于s，有c<\sqrt n个后缀小于s，当前是(1)否(0)出现过j==n的最短长度;
kmp:
nxt[i] 失配指针；
tri[i][0/1] 在i末尾接0/1之后转移到的i'位置 tri[i][0/1]=(i<n&&s[i+1]==0/1)?(i+1):(tri[nxt[i]][0/1])；
add[i] 在i末尾接0之后增加的小于s前缀的t的后缀个数 从i遍历nxt链统计p<n&&s[p+1]=='1'的个数；
pre[i'] 转移到i'之后为s的真前缀的t的后缀个数 pre[0]=0,pre[i]=pre[nxt[i]]+(i<n)；

bfs:
now: dp[i][k][c][fl];
for l=0,1:
    j'=tri[i][c];
    c'=j+add[i]*l;
    k'=k+c'+pre[i'];
    fl'=fl||(j'==n)
    new: dp[i'][k'][c'][fl'];
*/
int dp[N][K][sqK][2],nxt[N],tri[N][2],add[N],pre[N];
struct bfsnode {
    short j,k,c,fl;
};
signed main() {
    Cios;
    int _c,T;
    cin>>_c>>T;
    while (T--) {
        cin>>n>>k;
        for (int i=1;i<=n;i++) cin>>s[i];
        nxt[1]=0;
        for (int i=2,j=0;i<=n;i++) {
            while (j>0&&s[i]!=s[j+1]) j=nxt[j];
            if (s[i]==s[j+1]) j++;
            nxt[i]=j;
        }
        pre[0]=0;
        for (int i=1;i<=n;i++) {
            tri[i][0]=(i<n&&s[i+1]==0)?(i+1):tri[nxt[i]][0];
            tri[i][1]=(i<n&&s[i+1]==1)?(i+1):tri[nxt[i]][1];
            int cur=i,res=0;
            while (cur) {
                if (cur<n&&s[cur+1]=='1') res++;
                cur=nxt[cur];
            }
            add[i]=res;
            pre[i]=pre[nxt[i]]+(i<n);
        }
        queue<bfsnode> q;
        q.push({0,0,0,0});
        
        for (int i=1;i<=n;i++) s[i]=nxt[i]=tri[i][0]=tri[i][1]=add[i]=pre[i]=0;
    }
    return 0;
}

/*
cd $env:WORK; g++ -g P15650.cpp -o P15650.exe -std=c++14 -O2 -static; echo "finish"; .\P15650.exe; rm P15650.exe
cd $work && g++  P15650.cpp -o P15650 -std=c++14 -O2 && echo "finish" && ./P15650 && rm P15650
*/