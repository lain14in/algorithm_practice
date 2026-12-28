#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1222+5,mod=1e9+7;//打表发现最后一个必败态为1222
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int sg[N],vis[2*N];//异或可能大于两个操作数，故vis多开一位
void init(){//求mex
    for(int i=3;i<N;++i){
        for(int j=1;j<i-j;++j)
            vis[sg[j]^sg[i-j]]=i;//时间戳优化，省去每轮清空vis
        while(vis[sg[i]]==i)++sg[i];
    }
}
/*避免vis开2*N
int x=sg[j]^sg[i-j];
if(x<i)vis[x]=i;
*/
// void init(int n){//求mex
//     for(int i=1;i<=n;++i){
//         vector<int>vis(i+1);
//         for(int j=1;j<i-j;++j){
//             int x=sg[j]^sg[i-j];//拆成两个独立子游戏
//             if(x<=i)vis[x]=1;//标记可以到达的SG值
//         }
//         int k=0;
//         while(vis[k])++k;//寻找没出现过的最小非负整数
//         sg[i]=k;//mex
//     }
// }
void solve(){
    int n;cin>>n;
    if(n>1222||sg[n])cout<<"first\n";//或者n>=N，因为数组开的N，所以>=避免越界
    else cout<<"second\n";
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    init();
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}