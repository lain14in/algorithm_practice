//https://ac.nowcoder.com/acm/contest/28737/B
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e5+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int n,tr[N*31][2],tot;//每个数最多新增31个节点，tr[u][0/1]表示左右儿子，tot为节点编号
void insert(int x){
    int u=0;
    for(int i=30;i>=0;i--){
        int v=x>>i&1;
        if(!tr[u][v])tr[u][v]=++tot;
        u=tr[u][v];
    }
}
int query(int x){//查询已插入的数中与x异或的最大值
    int u=0,res=0;
    for(int i=30;i>=0;i--){
        int v=x>>i&1;
        if(tr[u][v^1]){//能走相反的,0^1=1
            res|=1<<i;
            u=tr[u][v^1];
        }
        else u=tr[u][v];//只能走相同的
    }
    return res;
}
void solve(){
    cin>>n;
    int ans=0;
    for(int i=1;i<=n;i++){
        int x;
        cin>>x;
        if(i>1)ans=max(ans,query(x));//查询当前数与前面所有数的最大异或值
        insert(x);//先查询再插入，保证选择两个不同位置的数
    }
    cout<<ans<<"\n";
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