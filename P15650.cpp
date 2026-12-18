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
#ifdef CLANGD_
#define K 10
#define N 10
#define sqK 5
#endif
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
int dp[K][sqK][N][2],nxt[N],tri[N][2],add[N],pre[N];
bool ch[K][sqK][N][2];
struct node {
    short j,k,c,fl;
    inline void _cl() {j=k=c=fl=0;}
    bool operator == (const node &p) const {return j==p.j&&k==p.k&&c==p.c&&fl==p.fl;}
}pd[K][sqK][N][2];
struct Queue {
    node qnode[N*sqK*K*2];
    int hd=0,tl=0;
    void push (node p) {qnode[tl++]=p;}
    int size () {return tl-hd;}
    node front () {return qnode[hd];}
    void pop () {hd++;}
    void clear() {hd=tl=0,qnode[0]={0,0,0,0};}
}q;
signed main() {
    Cios;
    int _c,T;
    cin>>_c>>T;
    for (int j=0;j<K;j++) {
        for (int o=0;o<sqK;o++) {
            for (int i=0;i<N;i++) dp[j][o][i][0]=dp[j][o][i][1]=1<<30;
        }
    }
    for (int i=0;i<=n;i++) s[i]=nxt[i]=tri[i][0]=tri[i][1]=add[i]=pre[i]=0;
    while (T--) {
        cin>>n>>k;
        string _s;
        cin>>_s;
        for (int i=1;i<=n;i++) s[i]=_s[i-1]-'0';
        nxt[1]=0;
        for (int i=2,j=0;i<=n;i++) {
            while (j>0&&s[i]!=s[j+1]) j=nxt[j];
            if (s[i]==s[j+1]) j++;
            nxt[i]=j;
        }
        pre[0]=0;
        for (int i=0;i<=n;i++) {
            tri[i][0]=(i<n&&s[i+1]==0)?(i+1):tri[nxt[i]][0];
            tri[i][1]=(i<n&&s[i+1]==1)?(i+1):tri[nxt[i]][1];
            add[i]=add[nxt[i]]+(i<n&&s[i+1]==1);
            if (i!=0) pre[i]=pre[nxt[i]]+(i<n);
        }
        q.clear();
        q.push({0,0,0,0});
        dp[0][0][0][0]=0;
        node res={-1,-1,-1,-1};
        while (q.size()) {
            auto [j,k,c,fl]=q.front();q.pop();
            if (k==::k&&fl==1) {
                res={j,k,c,fl};
                break;
            }
            short j0=tri[j][0],c0=c+add[j],k0=k+c0+pre[j0],fl0=fl||j0==n;
            if (k0<=::k&&c0<sqK&&dp[k][c][j][fl]+1<dp[k0][c0][j0][fl0]) {
                dp[k0][c0][j0][fl0]=dp[k][c][j][fl]+1;
                ch[k0][c0][j0][fl0]=0;
                pd[k0][c0][j0][fl0]={j,k,c,fl};
                q.push({j0,k0,c0,fl0});
            }
            short j1=tri[j][1],c1=c,k1=k+c1+pre[j1],fl1=fl||j1==n;
            if (k1<=::k&&c1<sqK&&dp[k][c][j][fl]+1<dp[k1][c1][j1][fl1]) {
                dp[k1][c1][j1][fl1]=dp[k][c][j][fl]+1;
                ch[k1][c1][j1][fl1]=1;
                pd[k1][c1][j1][fl1]={j,k,c,fl};
                q.push({j1,k1,c1,fl1});
            }
        }
        if (res==(node){-1,-1,-1,-1}) cout<<"Impossible\n";
        else {
            node cur=res;
            string ress="";
            while (!(cur==(node){0,0,0,0})) {
                ress.push_back(ch[cur.k][cur.c][cur.j][cur.fl]+'0');
                cur=pd[cur.k][cur.c][cur.j][cur.fl];
            }
            reverse(ress.begin(),ress.end());
            cout<<ress<<"\n";
        }
        for (int j=0;j<=k;j++) {
            for (int o=0;o<sqK;o++) {
                for (int i=0;i<=n;i++) dp[j][o][i][0]=dp[j][o][i][1]=1<<30;
            }
        }
        for (int i=0;i<=n;i++) s[i]=nxt[i]=tri[i][0]=tri[i][1]=add[i]=pre[i]=0;
    }
    return 0;
}

/*
cd $env:WORK; g++ -g P15650.cpp -o P15650.exe -std=c++14 -O2 -static; echo "finish"; .\P15650.exe; rm P15650.exe
cd $work && g++  P15650.cpp -o P15650 -std=c++14 -O2 && echo "finish" && ./P15650 && rm P15650
*/