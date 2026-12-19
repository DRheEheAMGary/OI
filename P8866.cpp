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
#define M 2
#define N 2
#endif
/*
st[i] 第i个栈；
bel[i] 第i种颜色的栈的编号；
cnt[i] 当前所有栈中i颜色的出现次数；
*/
int n,m,k,ai,tot,sp,a[M];
deque <int> st[N];
int bel[N],cnt[N],org[N];
vector <pair<int,int>> res;
queue <int> upd;
void push (int p) {
    res.push_back({p,0});
    upd.push(p);
    auto pt=st[p].size()?st[p].back():0;
    int vi=a[ai++];
    if (pt==vi) {
        st[p].pop_back();
        cnt[pt]--;
        if (cnt[pt]==0) tot--,bel[pt]=0;
    }
    else {
        st[p].push_back(vi);
        if (cnt[vi]==0) tot++,bel[vi]=p;
        cnt[vi]++;
    }
}
void merge (int x,int y) {
    res.push_back({x,y});
    if (st[x].front()!=st[y].front()) return;
    upd.push(x);
    upd.push(y);
    cnt[st[x].front()]-=2;
    if (cnt[st[x].front()]==0) tot--,bel[st[x].front()]=0;
    st[x].pop_front();
    st[y].pop_front();
}
/*
操作策略：
对于一张牌a[ai]=vi：
- 若vi出现过：（记这个存在的栈为u）
    - 若为栈底，则将vi压入sp，并且merge(u,sp)；
    - 若为栈顶，则将vi压入u。
- 若vi在场中没有出现过，并且当前场上除了sp的栈存在一个没有被占满(∃st.size<2)，随意挑选一个<2的栈放vi；
- 若vi在场中没有出现过，并且当前场上除了sp的栈都被占满(tot==2*n-2)，则从前往后依次遍历牌堆，找到第一个另一张牌在栈底的牌x，记当前x编号为xi，该栈栈顶牌为y。则：
    - 若y在[ai,xi]牌堆区间内出现奇数次，则将vi压入sp，将[ai,xi)区间内的牌按正常逻辑消除，此时将x压入bel[x]，并将sp改为bel[x]。
    - 若y在[ai,xi]牌堆区间内出现偶数次，则将vi压入bel[x]，将[ai,xi)区间内的牌正常消除，其中的y全部压入空栈抵消，最后把x压入sp抵消bel[x]底部x。
*/
signed main() {
    Cios;
    int T;
    cin>>T;
    while (T--) {
        cin>>n>>m>>k;
        for (int i=1;i<=m;i++) cin>>a[i];
        for (int i=1;i<n;i++) upd.push(i);
        ai=1,tot=0,sp=n;
        while (ai<=m) {
            int vi=a[ai];
            if (cnt[vi]) {
                int vii=bel[vi];
                if (st[vii].front()==vi) push(sp),merge(vii,sp);
                else push(vii);
            }
            else {
                if (tot<2*n-2) {
                    int cho=-1;
                    while (1) {
                        if (upd.front()!=sp&&st[upd.front()].size()<2) {
                            cho=upd.front();
                            upd.pop();
                            break;
                        }
                        upd.pop();
                    }
                    push(cho);
                }
                else {
                    int x=-1,xi=-1;
                    for (int i=ai+1;i<=m;i++) {
                        if (a[i]==vi||(bel[a[i]]&&st[bel[a[i]]].front()==a[i])) {
                            x=a[i];
                            xi=i;
                            break;
                        }
                    }
                    for (int i=ai+1;i<xi;i++) org[a[i]]=bel[a[i]];
                    if (x==vi) {
                        push(sp);
                        while (ai<xi) push(org[a[ai]]);
                        push(sp);
                    }
                    else {
                        int bx=bel[x],y=st[bel[x]].back(),ycnt=0;
                        for (int i=ai+1;i<xi;i++) {
                            if (a[i]==y) ycnt++;
                        }
                        if (ycnt&1) {
                            push(sp);
                            while (ai<xi) push(org[a[ai]]);
                            push(bx);
                            upd.push(sp);
                            sp=bx;
                        }
                        else {
                            push(bx);
                            while (ai<xi) push(org[a[ai]]);
                            push(sp);
                            merge(bx,sp);
                        }
                    }
                }
            }
        }
        cout<<res.size()<<"\n";
        for (auto [a,b]:res) {
            if (b==0) cout<<"1 "<<a<<"\n";
            else cout<<"2 "<<a<<" "<<b<<"\n";
        }
        res.clear();
        while (upd.size()) upd.pop();
        for (int i=1;i<=k;i++) bel[i]=cnt[i]=0;
        for (int i=1;i<=n;i++) st[i].clear();
    }
    return 0;
}

/*
g++ -g P8866.cpp -o P8866.exe -std=c++14 -O2 -static; echo "finish"; .\P8866.exe; rm P8866.exe
cd $work && g++  P8866.cpp -o P8866 -std=c++14 -O2 && echo "finish" && ./P8866 && rm P8866
*/