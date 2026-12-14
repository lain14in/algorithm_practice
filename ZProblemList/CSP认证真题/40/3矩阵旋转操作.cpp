//https://oj.shumeng.tech/p/CSP202512C
//75->100：每次所有元素大旋转不改整个矩阵，只根据当前旋转次数旋转改矩阵的操作
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=400+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
char a[N][N];
int n,rt;
char &at(int x,int y){//当前图片坐标->存储数组坐标
    if(rt==0)return a[x][y];
    if(rt==1)return a[n+1-y][x];
    if(rt==2)return a[n+1-x][n+1-y];
    return a[y][n+1-x];
}
void OP1(int u,int v,int L,int r){
    char b[11][11];
    for(int x=1;x<=L;++x)
        for(int y=1;y<=L;++y){
            if(r==1)b[x][y]=at(u+L-y,v+x-1);
            else if(r==2)b[x][y]=at(u+L-x,v+L-y);
            else b[x][y]=at(u+y-1,v+L-x);
        }
    for(int x=1;x<=L;++x)
        for(int y=1;y<=L;++y)
            at(u+x-1,v+y-1)=b[x][y];
}
void OP2(int u,int d,int l,int r,int o){
    if(o==1){
        for(int i=u;i<u+d-i;++i)
            for(int j=l;j<=r;++j)
                swap(at(i,j),at(u+d-i,j));
    }else{
        for(int i=u;i<=d;++i)
            for(int j=l;j<l+r-j;++j)
                swap(at(i,j),at(i,l+r-j));
    }
}
void solve(){
    cin>>n;
    rt=0;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j)cin>>a[i][j];
    int k,t;cin>>k>>t;
    vector<array<int,6>>s(t);//定长
    for(auto &op:s)
        for(int &x:op)cin>>x;
    for(int i=t-1;i>=0;--i){
        auto [op,u,v,x,y,z]=s[i];//所以这里可以auto []预定
        if(op==1){
            rt=(rt+z)%4;//当前旋转情况
            OP1(u,v,x,4-y/90);
        }else if(op==2){
            OP2(u,v,x,y,z);
        }
    }
    int nn=0,mm=0;
    while(nn<n&&at(nn+1,1)!='?')++nn;
    while(mm<n&&at(1,mm+1)!='?')++mm;
    cout<<nn<<' '<<mm<<'\n';
    for(int i=1;i<=nn;++i){
        for(int j=1;j<=mm;++j)cout<<at(i,j);
        cout<<'\n';
    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    solve();
    return 0;
}
/*
75分的代码：
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128;
using pii=pair<int,int>;
const int N=400+5,mod=1e9+7;
const double eps=1e-9,pi=2*acos(0);
char a[N][N],aa[N][N];
int n;
void OP1(int u,int v,int L,int r){
    if(r==0)return;
    for(int x=1;x<=L;++x)
        for(int y=1;y<=L;++y){
            if(r==1)aa[(u-1)+x][(v-1)+y]=a[(u-1)+L-y+1][(v-1)+x];
            else if(r==2)aa[(u-1)+x][(v-1)+y]=a[(u-1)+L-x+1][(v-1)+L-y+1];
            else if(r==3)aa[(u-1)+x][(v-1)+y]=a[(u-1)+y][(v-1)+L-x+1];
        }
    for(int i=u;i<=u+L-1;++i)
        for(int j=v;j<=v+L-1;++j)a[i][j]=aa[i][j];
}
void OP2(int u,int d,int l,int r,int o){
    if(o==1){
        for(int i=u;i<=(u+d-1)/2;++i)
            for(int j=l;j<=r;++j)swap(a[i][j],a[u+d-i][j]);
    }else{
        for(int i=u;i<=d;++i)
            for(int j=l;j<=(l+r-1)/2;++j)swap(a[i][j],a[i][l+r-j]);
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j)cin>>a[i][j];
    int k,t;cin>>k>>t;
    vector<vector<int>>s(t+1,vector<int>(6));
    for(int i=1;i<=t;++i)
        for(int j=0;j<6;++j)cin>>s[i][j];
    for(int i=t;i>=1;--i){
        int op=s[i][0];
        if(op==1){
            int u=s[i][1],v=s[i][2],L=s[i][3],d=s[i][4]/90,r=s[i][5];
            if(d==1)d=3;
            else if(d==3)d=1;
            OP1(1,1,n,r);
            OP1(u,v,L,d);
        }else{
            int u=s[i][1],d=s[i][2],l=s[i][3],r=s[i][4],o=s[i][5];
            OP2(u,d,l,r,o);
        }
    }
    int nn=n,mm=n;
    for(int i=1;i<=n;++i)if(a[i][1]=='?'){nn=i-1;break;}
    for(int j=1;j<=n;++j)if(a[1][j]=='?'){mm=j-1;break;}
    cout<<nn<<' '<<mm<<'\n';
    for(int i=1;i<=nn;++i){
        for(int j=1;j<=mm;++j)cout<<a[i][j];
        cout<<'\n';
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
*/