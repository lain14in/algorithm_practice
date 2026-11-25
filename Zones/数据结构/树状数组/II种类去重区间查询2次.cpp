//https://ac.nowcoder.com/acm/contest/19684/C
//种类去重 记区间至少两次的
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
int n;
vector<int>tr;
void add(int p,int x){
    for(;p<=n;p+=p&-p)tr[p]+=x;
}
int sum(int p){
    int r=0;
    for(;p;p-=p&-p)r+=tr[p];
    return r;
}
void solve(){
    int c,m;cin>>n>>c>>m;
    tr.resize(n+1);
    vector<int>a(n+1),head(n+1),last(c+1),sec(c+1),l(m+1),nxt(m+1),ans(m+1);
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int i=1;i<=m;++i){
        int r;cin>>l[i]>>r;
        nxt[i]=head[r];
        head[r]=i;
    }
/*  二维数组模拟链表存储信息
    vector<vector<pair<int,int>>>q(n+1);
    for(int i=1;i<=m;++i){
        int l,r;cin>>l>>r;
        q[r].push_back({l,i});
    }
*/
    int tot=0;
    for(int r=1;r<=n;++r){
        int x=a[r];
        if(last[x]){
            if(sec[x])add(sec[x],-1);
            else ++tot;
            add(last[x],1);
        }
        sec[x]=last[x];
        last[x]=r;
        for(int i=head[r];i;i=nxt[i])ans[i]=tot-sum(l[i]-1);
/*      二维数组模拟链表当中取答案
        for(auto [l,id]:q[r])
            ans[id]=tot-sum(l-1);
*/
    }
    for(int i=1;i<=m;++i)cout<<ans[i]<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--){
        solve();
    }
    return 0;
}