//https://ac.nowcoder.com/acm/contest/19684/F
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=3e5+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
int n,tr[N<<2],bit[N];//tr线段树找mex、bit树状数组数多少个数不变
struct Q{
    int l,r,id,mex;
};
bool cmpR(const Q &a,const Q &b){return a.r<b.r;}
bool cmpMex(const Q &a,const Q &b){return a.mex<b.mex;}
void update(int p,int l,int r,int x,int pos){//last[x]=pos，x的最近出现位置取原数组下标
    if(l==r){
        tr[p]=pos;
        return;
    }
    int mid=(l+r)>>1;
    if(x<=mid)update(p<<1,l,mid,x,pos);
    else update(p<<1|1,mid+1,r,x,pos);
    tr[p]=min(tr[p<<1],tr[p<<1|1]);//维护这段值域中最小的最近出现位置
}
int getmex(int p,int l,int r,int L){//[L,R]当中没出现的最小正整数（当前R）
    if(l==r)return l;
    int mid=(l+r)>>1;
    if(tr[p<<1]<L)return getmex(p<<1,l,mid,L);//左段有值未出现在查询区间，向左找
    return getmex(p<<1|1,mid+1,r,L);
}
void add(int p){//原数组下标p打上1的标记
    for(;p<=n;p+=p&-p)++bit[p];
}
int sum(int p){//返回原数组下标[1,p]的标记总数
    int r=0;
    for(;p;p-=p&-p)r+=bit[p];
    return r;
}
void solve(){
    cin>>n;
    vector<int>a(n+1);
    vector<pii>b(n);
    for(int i=1;i<=n;++i){
        cin>>a[i];
        b[i-1]={a[i],i};//{元素,原下标}，排序后可以通过second找回原下标
    }
    int m;cin>>m;
    vector<Q>q(m);
    vector<int>ans(m);
    for(int i=0;i<m;++i){
        cin>>q[i].l>>q[i].r;
        q[i].id=i;
    }
    sort(q.begin(),q.end(),cmpR);//扫描指针向右走
    int r=0;
    for(Q &t:q){
        while(r<t.r){//把线段树更新到当前询问的右端点
            ++r;
            if(a[r]<=n+1)update(1,1,n+1,a[r],r);
        }
        t.mex=getmex(1,1,n+1,t.l);//此时最近出现位置小于t.l的值，就是区间里缺失的值
    }
    sort(q.begin(),q.end(),cmpMex);
    sort(b.begin(),b.end());//值排序
    int j=0;//指向下一个还没打标记的元素
    for(Q &t:q){
        while(j<n&&b[j].first<t.mex){//把所有值小于当前mex的位置标成1
            add(b[j].second);//树状数组按原下标维护，所以用second
            ++j;
        }
        int same=sum(t.r)-sum(t.l-1);
        ans[t.id]=t.r-t.l+1-same;//区间长-不变位置数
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