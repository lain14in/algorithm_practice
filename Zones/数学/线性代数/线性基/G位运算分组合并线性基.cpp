//https://qoj.ac/contest/2908/problem/15320/statement/default
//ans=max(S,MaxXor(a_i & ~S))
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=5e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);

void solve(){
    int n;cin>>n;
    vector<ll>a(n);
    ll s=0,p[60]={},ans=0;
    for(ll &x:a)cin>>x,s^=x;
    for(ll x:a){
        x&=~s;//清除两组按位与必定为0的位置
        for(int i=59;i>=0;--i){
            if(!(x>>i&1))continue;
            if(!p[i]){//当前位没有基，直接插入
                p[i]=x;
                break;
            }
            x^=p[i];//消去当前最高位
        }
    }
    for(int i=59;i>=0;--i)ans=max(ans,ans^p[i]);//贪心求最大异或和
    cout<<max(s,ans)<<'\n';//1组还是2组（与其分开&，3合1异或只会让数字更大，故不用更大的组）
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