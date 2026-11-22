/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
typedef unsigned long long uintl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=2010,W=32;
constexpr intl inf=1ll<<60;
typedef array<uintl,W> Set;
map<Set,int> mp;
Set val[N];
int sz[N],stk[N],top,tot;
int getid (const Set &s) {
    auto [it,ok]=mp.emplace(s,tot+1);
    if (!ok) return it->second;
    val[++tot]=s;
    sz[tot]=0;
    for (int i=0;i<W;i++) sz[tot]+=__builtin_popcountll(s[i]);
    return tot;
}
signed main() {
    Cios;
    int T;
    cin>>T;
    while (T--) {
        int n;
        cin>>n;
        mp.clear();
        top=tot=0;
        int empty_id=getid(Set{});
        while (n--) {
            string op;
            cin>>op;
            if (op=="PUSH") stk[++top]=empty_id;
            else if (op=="DUP") stk[top+1]=stk[top],top++;
            else {
                int a=stk[top--],b=stk[top--];
                Set c{};
                if (op=="UNION") {
                    for (int i=0;i<W;i++) c[i]=val[a][i]|val[b][i];
                }
                else if (op=="INTERSECT") {
                    for (int i=0;i<W;i++) c[i]=val[a][i]&val[b][i];
                }
                else c=val[b],c[a>>6]|=1ull<<(a&63);
                stk[++top]=getid(c);
            }
            cout<<sz[stk[top]]<<"\n";
        }
        cout<<"***\n";
    }
    return 0;
}