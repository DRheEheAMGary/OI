/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc M=2e6+10,N=1000;
#ifdef CLANGD_
#define M 10
#define N 10
#endif
/*
st[i] 第i个栈；
cnt[i] 当前所有栈中i颜色的出现次数；
*/
int n,m,k,ai,sp,a[M];
deque <int> st[N];
int bel[N];
vector <pair<int,int>> res;
queue <int> upd;
void push (int p) {
    res.push_back({p,0});
    upd.push(p);
    auto pt=st[p].size()?st[p].back():0;
    int vi=a[ai++];
    if (pt==vi) {
        st[p].pop_back();
    }
    else{
        st[p].push_back(vi);
    }
}
void merge (int x,int y) {
    res.push_back({x,y});
    if (st[x].empty()||st[y].empty()) return;
    if (st[x].front()!=st[y].front()) return;
    upd.push(x);
    upd.push(y);
    st[x].pop_front();
    st[y].pop_front();
}
/*
操作策略：
*/
signed main() {
    Cios;
    return 0;
}

/*
g++ -g P8866.cpp -o P8866.exe -std=c++14 -O2 -static; echo "finish"; .\P8866.exe; rm P8866.exe
cd $work && g++  P8866.cpp -o P8866 -std=c++14 -O2 && echo "finish" && ./P8866 && rm P8866
*/