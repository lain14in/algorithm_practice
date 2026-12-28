#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=1000+5,MOD=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
ll fac[N],invfac[N];
char s[N][N];
bool ra[N],ca[N],rb[N],cb[N];//某行（列）是否存在A（B）
ll qpow(ll a,ll b){
    ll r=1;
    while(b){
        if(b&1)r=r*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return r;
}
void init(){
    fac[0]=1;
    for(int i=1;i<N;++i)fac[i]=fac[i-1]*i%MOD;
    invfac[N-1]=qpow(fac[N-1],MOD-2);
    for(int i=N-1;i>=1;--i)invfac[i-1]=invfac[i]*i%MOD;
}
ll C(int n,int m){
    if(n<m||m<0)return 0;
    return fac[n]*invfac[m]%MOD*invfac[n-m]%MOD;
}
ll F(int a,int x){//填a个，有x个禁填
    ll r=0;
    for(int i=0;i<=x;++i){
        if(i&1)r=(r-C(x,i)*fac[a-i]%MOD+MOD)%MOD;
        else r=(r+C(x,i)*fac[a-i]%MOD)%MOD;
    }
    return r;
}
void solve(){
    int n;cin>>n;               //r(c):都没有的行(列)数量
    int a=n,b=n,x=0,y=0,r=0,c=0;//a(b):还需要填入A(B)的数量;x(y):填A(B)时可能与B(A)重叠的禁止位置数量
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j){
            cin>>s[i][j];
            if(s[i][j]=='A'){
                ra[i]=ca[j]=1;
                --a;
            }else if(s[i][j]=='B'){
                rb[i]=cb[j]=1;
                --b;
            }
        }
    for(int i=1;i<=n;++i){
        if(!ra[i]&&!rb[i])++r;
        if(!ca[i]&&!cb[i])++c;
    }
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j){
            if(s[i][j]=='B'&&!ra[i]&&!ca[j])++x;
            if(s[i][j]=='A'&&!rb[i]&&!cb[j])++y;
        }
    ll ans=0;
    for(int i=0;i<=min(r,c);++i){
        ll t=C(r,i)*C(c,i)%MOD*fac[i]%MOD*F(a-i,x)%MOD*F(b-i,y)%MOD;
        if(i&1)ans=(ans-t+MOD)%MOD;
        else ans=(ans+t)%MOD;
    }
    cout<<ans;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    init();
    int T=1;
    // cin>>T;
    while(T--){
        solve();
    }
    return 0;
}