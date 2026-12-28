//https://qoj.ac/contest/1913/problem/9039
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,MOD=998244353;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    ll l,r;cin>>l>>r;
    ll y=l|1;
    if(2*y<=r)cout<<(l&1?"Alice\n":"Bob\n");
    else cout<<((r-l+1)&1?"Alice\n":"Bob\n");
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
由于双方操作的奇偶性固定，偶数玩家无法删除奇数，而奇数玩家可以提前删除偶数。
设 y=l|1 为不小于 l 的最小奇数，若 \(2y\le r\)，奇数玩家可以提前删除一个大于 \(r/2\) 的偶数倍，
使对方未来无数可删，故奇数玩家必胜；否则双方无法干扰对方，直接根据区间长度的奇偶性判断胜负。
打表
定义 dfs(x,s) 表示当前数字为 x，剩余数字集合为 s 时，当前玩家能否获胜。
- 存在一个后继状态是必败态，当前就是必胜态。
- 所有后继状态都是必胜态，当前就是必败态。
- 无法操作，当前也是必败态。
int l,r;
map<pii,int>mp;//记忆化，记录(x,s)对应的胜负
int dfs(int x,int s){//返回1表示必胜，0表示必败
    if(mp.count({x,s}))return mp[{x,s}];//已经算过
    for(int i=x;i<=r;i+=x){//枚举x的所有倍数
        int t=1<<(i-l);//数字i对应的二进制位
        if((s&t)&&!dfs(x+1,s^t))//数字存在且删除后对方必败
            return mp[{x,s}]=1;//当前必胜
    }
    return mp[{x,s}]=0;//没有操作能让对方必败，当前必败
}
void solve(){
    for(l=1;l<=10;++l){//枚举左端点
        for(r=l;r<=16;++r){//枚举右端点
            mp.clear();//不同区间重新搜索
            cout<<dfs(l,(1<<(r-l+1))-1)<<' ';//初始所有数字都存在
        }
        cout<<'\n';
    }
}
*/