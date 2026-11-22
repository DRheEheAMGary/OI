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
int k,n,a[N];
struct sub {
    intl val;
    vector <int> idx;
    inline void debug () {
        // cout<<"---\n";
        // cout<<val<<"\n";
        // for (auto i:idx) cout<<i<<" ";
        // cout<<"\n";
        // cout<<"---\n";
    }
};
inline sub merge (const sub &a,const sub &b) {
    sub nw;
    int l=a.idx.size();
    for (int i=0;i<l;i++) nw.idx.push_back(a.idx[i]),nw.idx.push_back(b.idx[i]),cout<<a.idx[i]<<" "<<b.idx[i]<<"\n";
    nw.val=(a.val+b.val)>>1;
    return nw;
}
signed main() {
    Cios;
    // freopen("mean.in","r",stdin);
    // freopen("mean.out","w",stdout);
    cin>>k;
    n=1<<k;
    intl sum=0;
    for (int i=1;i<=n;i++) cin>>a[i],sum+=a[i];
    if (sum%n!=0) return cout<<"-1\n",0;
    vector<sub> s1,s2,stp;
    for (int i=1;i<=n;i++) {
        if (a[i]&1) s1.push_back({a[i],{i}});
        else s2.push_back({a[i],{i}});
    }
    cout<<k<<"\n";
    while (s1.size()+s2.size()>1) {
        cout<<n/2<<"\n";
        while (s1.size()) {
            auto s11=s1.back();s1.pop_back();
            auto s12=s1.back();s1.pop_back();
            s11.debug();
            s12.debug();
            stp.push_back(merge(s11,s12));
        }
        while (s2.size()) {
            auto s21=s2.back();s2.pop_back();
            auto s22=s2.back();s2.pop_back();
            s21.debug();
            s22.debug();
            stp.push_back(merge(s21,s22));
        }
        while (stp.size()) {
            if (stp.back().val&1) s1.push_back(stp.back());
            else s2.push_back(stp.back());
            stp.pop_back();
        }
    }
    return 0;
}

/*
g++ -g mean.cpp -o mean.exe -std=c++14 -O2 -static; echo "finish"; .\mean.exe; rm mean.exe
cd $work && g++ mean.cpp -o mean -std=c++14 -O2 && echo "finish" && ./mean && rm mean
*/