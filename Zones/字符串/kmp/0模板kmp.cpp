//https://www.luogu.com.cn/problem/P3375
//kmp模板 O(n+m)
//模板串nxt:j初始0且始终非负,每轮至多+1,每次while至少-1,故while累计执行次数不超过m-1,总时间复杂度为O(2m);匹配O(n)。
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1e6+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int n,m,nxt[N];
string s,t;
void solve(){
    cin>>s>>t;
    n=s.size(),m=t.size();
    s=" "+s,t=" "+t;
    for(int i=2,j=0;i<=m;++i){//模式串t的next[i]数组(s[1~i]最长border长度j)
        while(j&&t[i]!=t[j+1])j=nxt[j];
        if(t[i]==t[j+1])++j;
        nxt[i]=j;
    }
    for(int i=1,j=0;i<=n;++i){//t和s匹配
        while(j&&s[i]!=t[j+1])j=nxt[j];//每次匹配失败去下一个Border匹配
        if(s[i]==t[j+1])++j;
        if(j==m){//匹配满足到了m个
            cout<<i-m+1<<'\n';//输出匹配开始的位置
            j=nxt[j];//保留最大真Border
        }
    }
    for(int i=1;i<=m;++i)cout<<nxt[i]<<' ';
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