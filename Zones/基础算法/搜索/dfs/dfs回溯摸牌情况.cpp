//0~9数字里面:给定13张麻将牌，每次摸入一张牌，判断能否组成四组刻子(111)或顺子(123)和一个对子(11)，然后打出指定的一张牌。
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=1e6+5;
int ok;
void dfs(int t,int a,int b,int c,vector<int>p){
    if(ok)return;
    if(t==5){
        if(c==1&&a+b==4)ok=1;
        return;
    }
    int i=1;
    while(i<=9&&!p[i])++i;
    if(i==10)return;
    if(p[i]>=3){//刻
        p[i]-=3;
        dfs(t+1,a+1,b,c,p);
        p[i]+=3;
    }
    if(i<=7&&p[i+1]&&p[i+2]){//顺
        --p[i],--p[i+1],--p[i+2];
        dfs(t+1,a,b+1,c,p);
        ++p[i],++p[i+1],++p[i+2];
    }
    if(!c&&p[i]>=2){//对
        p[i]-=2;
        dfs(t+1,a,b,c+1,p);
        p[i]+=2;
    }
}
void solve(){
    int q;cin>>q;
    vector<int>p(10);
    for(int i=0,t;i<13;++i)cin>>t,++p[t];
    while(q--){
        int x,y;cin>>x>>y;
        ++p[x];
        ok=0;
        dfs(0,0,0,0,p);
        if(ok)cout<<"YES\n";
        else cout<<"NO\n";
        --p[y];
    }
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