//https://ac.nowcoder.com/acm/contest/145170/C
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
//c0、c1分别表示执行完当前指令后，所有可能的结果串中，末尾连续0、连续1的最大长度，值为0表示无法以该字符结尾。
void solve(){
    int n,k;cin>>n>>k;
    string s;cin>>s;
    int c0=1,c1=0;
    for(char c:s){
        if(c=='0')++c0,c1=0;
        else if(c=='1')++c1,c0=0;
        else if(c=='?')++c0,++c1;
        else if(c=='C'){
            if(c0)++c0;
            if(c1)++c1;
        }else if(c=='F'){
            swap(c0,c1);
            if(c0)c0=1;
            if(c1)c1=1;
        }
        if(c1>=k){cout<<"Yes\n";return;}
    }
    cout<<"No\n";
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
由于后续指令只与末尾字符有关，使用线性 DP 维护上述两个状态。
遇到 0/1 就延长对应状态并清空另一状态，遇到 ? 就同时延长两个状态，遇到 C 就延长已有的非零状态，
遇到 F 就交换两个状态并将非零长度重置为 1。任意时刻 c1>=k 即可输出 Yes。
*/