/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=1e4+10;
class BigInt {
    static intc B=1e9,W=9;
    typedef unsigned long long ull;
    vector<int> d;
    int sgn;
    void trim () {
        while (!d.empty()&&d.back()==0) d.pop_back();
        if (d.empty()) sgn=0;
    }
    static int cmp_abs (const BigInt& a,const BigInt& b) {
        if (a.d.size()!=b.d.size()) return a.d.size()<b.d.size()?-1:1;
        for (int i=(int)a.d.size()-1;i>=0;i--) {
            if (a.d[i]!=b.d[i]) return a.d[i]<b.d[i]?-1:1;
        }
        return 0;
    }
    static vector<int> add_abs (const vector<int>& a,const vector<int>& b) {
        vector<int> res;
        int n=max(a.size(),b.size()),carry=0;
        res.reserve(n+1);
        for (int i=0;i<n||carry;i++) {
            int cur=carry+(i<(int)a.size()?a[i]:0)+(i<(int)b.size()?b[i]:0);
            if (cur>=B) cur-=B,carry=1;
            else carry=0;
            res.push_back(cur);
        }
        return res;
    }
    static vector<int> sub_abs (const vector<int>& a,const vector<int>& b) {
        vector<int> res(a.size());
        int borrow=0;
        for (int i=0;i<(int)a.size();i++) {
            int cur=a[i]-borrow-(i<(int)b.size()?b[i]:0);
            if (cur<0) cur+=B,borrow=1;
            else borrow=0;
            res[i]=cur;
        }
        return res;
    }
    static BigInt mul_abs (const BigInt& a,const BigInt& b) {
        if (!a.sgn||!b.sgn) return BigInt(0);
        BigInt res;
        res.d.assign(a.d.size()+b.d.size(),0);
        res.sgn=1;
        for (int i=0;i<(int)a.d.size();i++) {
            intl carry=0;
            for (int j=0;j<(int)b.d.size();j++) {
                intl cur=res.d[i+j]+1ll*a.d[i]*b.d[j]+carry;
                res.d[i+j]=(int)(cur%B);
                carry=cur/B;
            }
            res.d[i+b.d.size()]+=(int)carry;
        }
        res.trim();
        return res;
    }
    static BigInt mul_low_abs (const BigInt& a,ull x) {
        if (!a.sgn||!x) return BigInt(0);
        BigInt res;
        res.d.reserve(a.d.size()+2);
        ull carry=0;
        for (int i=0;i<(int)a.d.size()||carry;i++) {
            ull cur=carry+(i<(int)a.d.size()?1ull*(ull)a.d[i]*x:0ull);
            res.d.push_back((int)(cur%B));
            carry=cur/B;
        }
        res.sgn=1;
        res.trim();
        return res;
    }
    static pair<BigInt,BigInt> divmod_low_abs (const BigInt& a,ull x) {
        assert(x!=0);
        if (!a.sgn) return {BigInt(0),BigInt(0)};
        BigInt q;
        q.d.assign(a.d.size(),0);
        ull rem=0;
        for (int i=(int)a.d.size()-1;i>=0;i--) {
            ull cur=rem*B+(ull)a.d[i];
            q.d[i]=(int)(cur/x);
            rem=cur%x;
        }
        q.sgn=1;
        q.trim();
        return {q,BigInt((intl)rem)};
    }
    static pair<BigInt,BigInt> divmod_abs (const BigInt& a,const BigInt& b) {
        assert(b.sgn!=0);
        if (!a.sgn||cmp_abs(a,b)<0) {
            BigInt r=a;
            if (r.sgn) r.sgn=1;
            return {BigInt(0),r};
        }
        int m=(int)b.d.size();
        if (m==1) return divmod_low_abs(a,(ull)b.d[0]);
        ull k=(ull)B/((ull)b.d.back()+1ull);
        BigInt na=mul_low_abs(a,k),nb=mul_low_abs(b,k);
        int n=(int)na.d.size();
        BigInt q,rem(0);
        q.d.assign(n,0);
        q.sgn=1;
        for (int i=n-1;i>=0;i--) {
            if (!rem.sgn) {
                if (na.d[i]>0) rem.d.push_back(na.d[i]),rem.sgn=1;
            } else {
                rem.d.insert(rem.d.begin(),na.d[i]);
            }
            if ((int)rem.d.size()<m) continue;
            intl r2=((int)rem.d.size()>m?rem.d[m]:0),r1=rem.d[m-1];
            intl qh=(r2*B+r1)/nb.d[m-1];
            if (qh>=B) qh=B-1;
            if (qh>0) {
                BigInt prod=mul_low_abs(nb,(ull)qh);
                while (cmp_abs(rem,prod)<0) {
                    qh--;
                    prod-=nb;
                }
                rem-=prod;
                q.d[i]=(int)qh;
            }
        }
        q.trim();
        BigInt r=divmod_low_abs(rem,k).first;
        return {q,r};
    }
    public:
    BigInt (intl x=0) {
        if (!x) {
            sgn=0;
            return;
        }
        sgn=(x<0?-1:1);
        ull ux=(x<0?0ull-(ull)x:(ull)x);
        while (ux) d.push_back((int)(ux%B)),ux/=B;
    }
    BigInt (const string& s) {
        sgn=1;
        int st=0;
        if (!s.empty()&&(s[0]=='-'||s[0]=='+')) {
            if (s[0]=='-') sgn=-1;
            st=1;
        }
        for (int i=(int)s.size()-1;i>=st;i-=W) {
            int x=0,l=max(st,i-W+1);
            for (int j=l;j<=i;j++) x=x*10+(s[j]-'0');
            d.push_back(x);
        }
        trim();
    }
    inline BigInt abs () const {
        BigInt res=*this;
        if (res.sgn) res.sgn=1;
        return res;
    }
    inline BigInt operator- () const {
        BigInt res=*this;
        if (res.sgn) res.sgn=-res.sgn;
        return res;
    }
    friend bool operator< (const BigInt& a,const BigInt& b) {
        if (a.sgn!=b.sgn) return a.sgn<b.sgn;
        if (!a.sgn) return false;
        return a.sgn==1?cmp_abs(a,b)<0:cmp_abs(a,b)>0;
    }
    friend inline bool operator> (const BigInt& a,const BigInt& b) { return b<a; }
    friend inline bool operator<= (const BigInt& a,const BigInt& b) { return !(b<a); }
    friend inline bool operator>= (const BigInt& a,const BigInt& b) { return !(a<b); }
    friend inline bool operator== (const BigInt& a,const BigInt& b) { return a.sgn==b.sgn&&a.d==b.d; }
    friend inline bool operator!= (const BigInt& a,const BigInt& b) { return !(a==b); }
    friend BigInt operator+ (const BigInt& a,const BigInt& b) {
        if (!a.sgn) return b;
        if (!b.sgn) return a;
        BigInt res;
        if (a.sgn==b.sgn) {
            res.d=add_abs(a.d,b.d);
            res.sgn=a.sgn;
            return res;
        }
        int c=cmp_abs(a,b);
        if (!c) return BigInt(0);
        if (c>0) res.d=sub_abs(a.d,b.d),res.sgn=a.sgn;
        else res.d=sub_abs(b.d,a.d),res.sgn=b.sgn;
        res.trim();
        return res;
    }
    friend BigInt operator- (const BigInt& a,const BigInt& b) {
        if (!b.sgn) return a;
        if (!a.sgn) return -b;
        int bs=-b.sgn;
        BigInt res;
        if (a.sgn==bs) {
            res.d=add_abs(a.d,b.d);
            res.sgn=a.sgn;
            return res;
        }
        int c=cmp_abs(a,b);
        if (!c) return BigInt(0);
        if (c>0) res.d=sub_abs(a.d,b.d),res.sgn=a.sgn;
        else res.d=sub_abs(b.d,a.d),res.sgn=bs;
        res.trim();
        return res;
    }
    friend BigInt operator* (const BigInt& a,const BigInt& b) {
        BigInt res=mul_abs(a,b);
        if (res.sgn) res.sgn=a.sgn*b.sgn;
        return res;
    }
    friend BigInt operator* (const BigInt& a,intl b) {
        if (!a.sgn||!b) return BigInt(0);
        ull ub=(b<0?0ull-(ull)b:(ull)b);
        if (ub>10000000000ull) return a*BigInt(b);
        BigInt res=mul_low_abs(a,ub);
        res.sgn=a.sgn*(b<0?-1:1);
        return res;
    }
    friend inline BigInt operator* (intl a,const BigInt& b) { return b*a; }
    friend pair<BigInt,BigInt> divmod (const BigInt& a,const BigInt& b) {
        auto [q,r]=divmod_abs(a,b);
        if (q.sgn) q.sgn=a.sgn*b.sgn;
        if (r.sgn) r.sgn=a.sgn;
        return {q,r};
    }
    friend BigInt operator/ (const BigInt& a,const BigInt& b) { return divmod(a,b).first; }
    friend BigInt operator% (const BigInt& a,const BigInt& b) { return divmod(a,b).second; }
    friend BigInt operator/ (const BigInt& a,intl b) {
        assert(b!=0);
        if (!a.sgn) return BigInt(0);
        ull ub=(b<0?0ull-(ull)b:(ull)b);
        if (ub>10000000000ull) return a/BigInt(b);
        BigInt res=divmod_low_abs(a,ub).first;
        if (res.sgn) res.sgn=a.sgn*(b<0?-1:1);
        return res;
    }
    friend inline BigInt operator/ (intl a,const BigInt& b) { return BigInt(a)/b; }
    friend BigInt operator% (const BigInt& a,intl b) {
        assert(b!=0);
        if (!a.sgn) return BigInt(0);
        ull ub=(b<0?0ull-(ull)b:(ull)b);
        if (ub>10000000000ull) return a%BigInt(b);
        BigInt res=divmod_low_abs(a,ub).second;
        if (res.sgn) res.sgn=a.sgn;
        return res;
    }
    friend inline BigInt operator% (intl a,const BigInt& b) { return BigInt(a)%b; }
    friend inline BigInt operator+ (const BigInt& a,intl b) { return a+BigInt(b); }
    friend inline BigInt operator+ (intl a,const BigInt& b) { return BigInt(a)+b; }
    friend inline BigInt operator- (const BigInt& a,intl b) { return a-BigInt(b); }
    friend inline BigInt operator- (intl a,const BigInt& b) { return BigInt(a)-b; }
    inline BigInt& operator+= (const BigInt& b) { return *this=*this+b; }
    inline BigInt& operator-= (const BigInt& b) { return *this=*this-b; }
    inline BigInt& operator*= (const BigInt& b) { return *this=*this*b; }
    inline BigInt& operator/= (const BigInt& b) { return *this=*this/b; }
    inline BigInt& operator%= (const BigInt& b) { return *this=*this%b; }
    inline BigInt& operator+= (intl b) { return *this=*this+b; }
    inline BigInt& operator-= (intl b) { return *this=*this-b; }
    inline BigInt& operator*= (intl b) { return *this=*this*b; }
    inline BigInt& operator/= (intl b) { return *this=*this/b; }
    inline BigInt& operator%= (intl b) { return *this=*this%b; }
    string to_string () const {
        if (!sgn) return "0";
        string s=(sgn<0?"-":"");
        s+=std::to_string(d.back());
        for (int i=(int)d.size()-2;i>=0;i--) {
            string buf(W,'0');
            int x=d[i];
            for (int j=W-1;j>=0;j--) buf[j]=(char)('0'+x%10),x/=10;
            s+=buf;
        }
        return s;
    }
    friend istream& operator>> (istream& is,BigInt& a) {
        string s;
        if (is>>s) a=BigInt(s);
        return is;
    }
    friend ostream& operator<< (ostream& os,const BigInt& a) { return os<<a.to_string(); }
};
int n,a[N];
signed main() {
    Cios;
    cin>>n;
    for (int i=1;i<=n;i++) {
        cin>>a[i];
    } 
    if (n==1) {
        if (a[1]==0) cout<<1<<"\n";
        else cout<<0<<"\n";
        return 0;
    }
    intl sum=0;
    for (int i=1;i<=n;i++) {
        sum+=a[i];
        if (a[i]==0) return cout<<0<<"\n",0;
    }
    if (sum!=2*n-2) return cout<<0<<"\n",0;
    BigInt res=1;
    for (int i=1;i<=n-2;i++) res*=i;
    for (int i=1;i<=n;i++) {
        for (int j=1;j<a[i];j++) res/=j;
    }
    cout<<res<<"\n";
    return 0;
}
