//https://ac.nowcoder.com/acm/contest/145170/E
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
//甲f: j-i<=ai+aj   乙g: j-i<=ai-aj
//甲f: j-aj<=i+ai   乙g: j+aj<=i+ai
//移项后得到只需要维护最小的位置
void solve(){
    int n;cin>>n;
    vector<ll>a(n+1);
    vector<int>f(n+1),g(n+1);
    for(int i=1;i<=n;++i)cin>>a[i];
    ll mn1=INF,mn2=INF;
    for(int i=n;i>=1;--i){
        f[i]=(mn1<=i+a[i]);//甲能否走到乙必败的位置
        g[i]=(mn2<=i+a[i]);//乙能否走到甲必败的位置
        if(!g[i])mn1=min(mn1,i-a[i]);//维护乙最小必败位置
        if(!f[i])mn2=min(mn2,i+a[i]);//维护甲最小必败位置
    }
    for(int i=1;i<=n;++i)cout<<f[i];
    cout<<'\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
/*
由于棋子只能向右移动，考虑从右往左递推甲乙各自的胜负状态，能走到对手必败的位置就必胜。
朴素做法需要枚举右侧所有位置，观察移动条件，将其分别变形为 \(j-a_j\le i+a_i\) 和 \(j+a_j\le i+a_i\)，
发现只需要维护右侧对手必败位置对应的最小值，即可将转移从 \(O(n)\) 优化至 \(O(1)\)。
*/