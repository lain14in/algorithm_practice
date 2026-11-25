//https://ac.nowcoder.com/acm/contest/19684/B
//按右端点离线处理，用树状数组把区间去重计数变成区间求和
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
int n,tr[N],pre[N];
void add(int p,int x){
    for(;p<=n;p+=p&-p)tr[p]+=x;
}
int sum(int p){
    int res=0;
    for(;p;p-=p&-p)res+=tr[p];
    return res;
}
void solve(){
    cin>>n;
    vector<int>a(n+1);
    for(int i=1;i<=n;++i)cin>>a[i];
    int m;cin>>m;
    vector<int>ans(m);
    vector<vector<pii>>q(n+1);
    for(int i=0;i<m;++i){
        int l,r;cin>>l>>r;
        q[r].push_back({l,i});
    }
    for(int r=1;r<=n;++r){
        int x=a[r];
        if(pre[x])add(pre[x],-1);//上次出现的位置撤标记
        add(r,1);//当前加标记+1
        pre[x]=r;
        if(q[r].empty())continue;
        int sr=sum(r);
        for(auto [l,id]:q[r])ans[id]=sr-sum(l-1);
    }
    for(int x:ans)cout<<x<<'\n';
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
/*
固定右端点 \(r\) 后，一种贝壳是否出现在 \([l,r]\)，只需看它在前 \(r\) 个位置里最后一次出现的位置是否至少为 \(l\)。
因此，代码把询问按右端点放进 q[r]，从左往右扫描，用 pre[x] 记录贝壳 x 的最新位置。每遇到一颗贝壳，
就在树状数组中撤掉它的旧标记，在当前位置标 1，再用 sum(r)-sum(l-1) 回答 q[r] 里的询问，最后按原编号输出。
*/