/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
const string __id="7";
intc N=1e5+10;
constexpr intl inf=1ll<<60;
int cid,T,n,m;
intl k,a[N];
map<intl,intl> mp;
signed main() {
    Cios;
    // freopen(("tanghulu"+__id+".in").c_str(),"r",stdin);
    // freopen("tanghulu.out","w",stdout);
    cin>>cid>>T;
    while (T--) {
        cin>>n>>m>>k;
        for (int i=1;i<=n;i++) cin>>a[i];
        sort(a+1,a+n+1);
        mp.clear();
        for (int i=1;i<=n;) {
            int j=i;
            while (j<=n&&a[j]==a[i]) j++;
            mp.emplace_hint(mp.end(),a[i],j-i);
            i=j;
        }
        intl ans=0;
        bool flag=1;
        for (int i=1;i<=m;i++) {
            intl b,c;
            cin>>b>>c;
            if (!flag) continue;
            auto it=mp.lower_bound(b);
            intl add=0;
            while (c>0&&it!=mp.end()) {
                intl val=it->first,cnt=it->second,d=val-b+1;
                if (cnt<=c/d) {
                    c-=cnt*d;
                    add+=cnt;
                    it=mp.erase(it);
                }
                else {
                    intl q=c/d,rem=c%d,rcnt=cnt-q-(rem>0);
                    add+=q;
                    if (rcnt==0) mp.erase(it);
                    else it->second=rcnt;
                    if (rem>0) mp[val-rem]+=1;
                    c=0;
                }
            }
            if (add>0&&b-1>0) mp[b-1]+=add;
            if (c>0) {
                if (mp.empty()) {
                    flag=0;
                    continue;
                }
                auto it1=prev(mp.end());
                intl cur=it1->first;
                if (--(it1->second)==0) mp.erase(it1);
                while (c>0) {
                    while (cur<b) {
                        if (mp.empty()) {
                            flag=0;
                            break;
                        }
                        auto it2=prev(mp.end());
                        intl y=it2->first;
                        if (y<=k) {
                            flag=0;
                            break;
                        }
                        if (--(it2->second)==0) mp.erase(it2);
                        cur+=y-k;
                        ans++;
                    }
                    if (!flag) break;
                    intl d=cur-b+1;
                    if (c>=d) c-=d,cur=b-1;
                    else cur-=c,c=0;
                }
                if (flag&&cur>0) mp[cur]+=1;
            }
        }
        cout<<(flag?ans:-1)<<"\n";
    }
    // fflush(stdout);
    // system(("diff tanghulu"+__id+".ans tanghulu.out 1>diff.txt").c_str());
    return 0;
}

/*
g++ -g A.cpp -o A.exe -std=c++14 -O2 -static; echo "finish"; .\A.exe; rm A.exe
cd $work/LuoguCompetition/LGR-314 && g++ A.cpp -o A -std=c++14 -O2 && echo "finish" && ./A && rm A
*/



