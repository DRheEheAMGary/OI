/*---------------------
by DRheEheAM (awa)-----
love hanser forever!---
---------------------*/
#include<bits/stdc++.h>
using namespace std;
#define intc constexpr int
typedef long long intl;
#define Cios ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
intc N=5e5+10;
class List {
    struct ListNode {
        ListNode *lst,*nxt;
        int val;
    }pool[N];
    int cnt=0;
    ListNode *fd[N];
    public: 
    List () =default;
    List (int val) {
        cnt=1;
        pool[1]={nullptr,nullptr,val};
        fd[val]=pool+1;
    }
    void insert (int x,int val) {
        ListNode *ptr=fd[x];
        pool[++cnt]={ptr,ptr->nxt,val};
        ptr->nxt=pool+cnt;
        if (pool[cnt].nxt!=nullptr) pool[cnt].nxt->lst=pool+cnt;
        fd[val]=pool+cnt;
    }
    intl remove (int x,int y) {
        intl resp=0,resq=0;
        ListNode *p=fd[x]->lst,*q=fd[y]->lst;
        while (p!=nullptr||q!=nullptr) {
            if (p==fd[y]) {
                fd[y]->nxt=fd[x],fd[x]->lst=fd[y];
                return resp;
            }
            if (q==fd[x]) {
                fd[x]->nxt=fd[y],fd[y]->lst=fd[x];
                return resq;
            }
            if (p!=nullptr) resp+=p->val,p=p->lst;
            if (q!=nullptr) resq+=q->val,q=q->lst;
        }
        return -1;
    }
};
signed main() {
    Cios;
    int q;
    cin>>q;
    List ls(0);
    for (int i=1;i<=q;i++) {
        int op,x,y;
        cin>>op>>x;
        if (op==1) ls.insert(x,i);
        if (op==2) cin>>y,cout<<ls.remove(x,y)<<"\n";
    }
    return 0;
}