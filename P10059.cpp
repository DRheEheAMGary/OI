/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=1e5+10,lN=18;
constexpr int inf=0x7fffffff;
int n,k;
intl a[N];
template <class tp> class STable {
    tp mx[lN][N],mn[lN][N];
    int lg[N];
    inline const tp max (tp a,tp b) {return (a>b?a:b);}
    inline const tp min (tp a,tp b) {return (a>b?b:a);}
    public:
    void init () {
        lg[1]=0;
        for (int i=2;i<=n;i++) lg[i]=lg[i/2]+1;
        for (int i=1;i<=n;i++) mx[0][i]=mn[0][i]=a[i];
        for (int j=1;j<18;j++) {
            for (int i=1;i+(1<<j)-1<=n;i++) 
                mx[j][i]=max(mx[j-1][i],mx[j-1][i+(1<<(j-1))]),
                mn[j][i]=min(mn[j-1][i],mn[j-1][i+(1<<(j-1))]);
        }
    }
    inline tp getMin (int l,int r) {
        int len=r-l+1;
        int llen=lg[len];
        return min(mn[llen][l],mn[llen][r-(1<<llen)+1]);
    }
    inline tp getMax (int l,int r) {
        int len=r-l+1;
        int llen=lg[len];
        return max(mx[llen][l],mx[llen][r-(1<<llen)+1]);
    }
    inline tp delta (int l,int r) {return getMax(l,r)-getMin(l,r);}
};
signed main() {
    Cios;
    int T;
    cin>>T;
    while (T--) {
        cin>>n>>k;
        for (int i=1;i<=n;i++) cin>>a[i];
        STable<intl> st;
        st.init();
        intl x=inf,len=n-k+1;
        for (int i=1;i<=n-len+1;i++) x=min(x,st.delta(i,i+len-1));
        intl l=1,r=n-k+1;
        while (l<=r) {
            intl mid=(l+r)>>1;
            intl cnt=0;
            for (int i=1;i<=n-mid+1;i++) cnt+=(st.delta(i,i+mid-1)>=x);
            if (cnt>=k) r=mid-1,len=mid;
            else l=mid+1;
        }
        cout<<x<<" "<<len<<"\n";
    }
    return 0;
}