//https://codeforces.com/contest/2293/problem/E
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll get(vector<ull>&a){//分组循环 统计i<j且ai=aj的数量（等价于map但处理大数据量更快）
    sort(a.begin(),a.end());
    ll ans=0;
    for(int i=0,j;i<(int)a.size();i=j){
        j=i+1;
        while(j<(int)a.size()&&a[i]==a[j])++j;
        ll cnt=j-i;
        ans+=cnt*(cnt-1)/2;
    }
    return ans;
}
//等价这个但是数据量太大了map会慢
// ll get(vector<ll>&a){
//     map<ll,ll>cnt;
//     ll ans=0;
//     for(ll x:a)ans+=cnt[x]++;
//     return ans;
// }
void solve(){
    int n,m;cin>>n>>m;
    vector<ull>w(m+1),a,b;
    for(int i=0;i<=m;++i)w[i]=rng();
    shuffle(w.begin(),w.end(),rng);//随机打乱权值顺序
    for(int i=1;i<=n;++i){
        string s;cin>>s;
        s='0'+s+'0';
        ull h=0;
        for(int j=0;j<=m;++j)
            if(s[j]!=s[j+1])h^=w[j];
        a.push_back(h);//保存原差分串的哈希值
        for(int j=0;j<=m;++j)//把一个长m+1的字符串用一个64位的哈希值表示，方便判异同
            b.push_back(h^w[j]);//保存分别翻转一个位置后的哈希值
    }
    ll same=get(a),t=get(b);//same原本相同数对，t翻转一位后相同的数对
    cout<<(t-same*(m+1))/2<<'\n';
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
原本完全相同的字符串，双方翻转同一个位置就会得到相同结果，共有 m+1 种，但题目不允许统计它们。
而每一对合法字符串都会被统计两次。
因此，在没有哈希碰撞的情况下：t=same*(m+1)+2*ans
*/