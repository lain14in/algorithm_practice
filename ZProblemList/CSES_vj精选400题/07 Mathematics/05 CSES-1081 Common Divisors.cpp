#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ill=__int128_t;
const int N=1e6+5;
int spf[N];
vector<int>pri;
void init(){
    for(int i=2;i<N;++i){
        if(!spf[i])spf[i]=i,pri.push_back(i);
        for(int p:pri){
            if(p>spf[i]||1LL*i*p>=N)break;
            spf[i*p]=p;
        }
    }
}
void SPF(int x,vector<int>&a){
    vector<pair<int,int>>f;
    while(x>1){
        int p=spf[x],c=0;
        while(x%p==0)x/=p,++c;
        f.push_back({p,c});
    }
    vector<int>d={1};
    for(auto [p,c]:f){
        int sz=d.size(),v=1;
        for(int j=1;j<=c;++j){
            v*=p;
            for(int i=0;i<sz;++i)d.push_back(d[i]*v);
        }
    }
    for(int x:d)++a[x];
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    init();
    int n,mx=0;cin>>n;
    vector<int>a(N);
    while(n--){
        int t,i;cin>>t;
        mx=max(mx,t);
        SPF(t,a);
    }
    for(int i=mx;i>=1;--i){
        if(a[i]>=2){cout<<i;return 0;}
    }
    cout<<1;
    return 0;
}