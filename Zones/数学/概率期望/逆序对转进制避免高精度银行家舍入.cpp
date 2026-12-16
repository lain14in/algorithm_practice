//https://vjudge.net/problem/CSES-1728#author=translator:1281309:zh
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=long double;
using i128=__int128;
using pii=pair<int,int>;
const int N=2e5+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
void solve(){
    int n;cin>>n;
    vector<ll>r(n+1),a(n+1);//a[i]:放大2e6后的r[1]*r[2]*...*r[i]混合进制表示的权重数
    for(int i=1;i<=n;++i)cin>>r[i];
    for(int i=1;i<=n;++i)
        for(int j=i+1;j<=n;++j){
            ll cnt=0,d=r[i]*r[j];
            for(ll k=1;k<=r[i];++k)
                cnt+=min(k-1,r[j]);
            cnt*=2e6;//处理银行家舍入的小数中点，故放大2*10^6倍
            a[0]+=cnt/d;//累加整数部分
            for(int k=1;k<=n;++k){//处理余数部分
                cnt=cnt%d*r[k];//取余放大
                a[k]+=cnt/d;//累加商
            }
        }
    bool rem=0;
    for(int i=n;i>=1;--i){//低到高进位
        a[i-1]+=a[i]/r[i];//溢出部分进位
        rem|=(a[i]%r[i]!=0);//进位后是否还有余数
    }
    ll ans=a[0]/2;//截至6位小数转整
    if(a[0]%2&&(rem||ans%2))++ans;//(第7位过半)且(进位后有余数 或 第5位奇数)则进一位
    cout<<ans/(ll)1e6<<'.'<<setw(6)<<setfill('0')<<ans%(ll)1e6;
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