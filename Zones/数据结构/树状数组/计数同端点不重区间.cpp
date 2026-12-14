//https://codeforces.com/contest/2293/problem/C
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int tr[N],n;
void add(int x,int k){
    for(;x<=n;x+=x&-x)tr[x]+=k;
}
int query(int x){
    int r=0;
    for(;x;x-=x&-x)r+=tr[x];
    return r;
}
//树状数组：维护每个元素最后一次出现的位置，枚举当前元素前两次出现的位置，
//判断中间不同元素的个数是否等于区间长度。
void solve(){
    cin>>n;
    fill(tr+1,tr+n+1,0);
    ll ans=0;
    map<int,pii>mp;
    for(int i=1;i<=n;++i){
        int a;cin>>a;
        auto &[x,y]=mp[a];
        if(x&&query(i-1)-query(x)==i-x-1)++ans;
        if(y&&query(i-1)-query(y)==i-y-1)++ans;
        if(x)add(x,-1);
        add(i,1);
        y=x,x=i;
    }
    cout<<ans<<'\n';
}
/*滑动窗口：维护以当前位置前一位结尾的最长无重复子数组，统计窗口内及左边界前一位与当前元素相同的个数。
void solve2(){
    int n;cin>>n;
    vector<int>a(n+1);
    map<int,int>cnt;
    ll ans=0;
    for(int l=1,r=1;r<=n;++r){
        cin>>a[r];
        ans+=cnt[a[r]];
        if(l>1&&a[l-1]==a[r])ans++;
        while(cnt[a[r]])cnt[a[l++]]--;
        cnt[a[r]]++;
    }
    cout<<ans<<'\n';
}
*/
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}