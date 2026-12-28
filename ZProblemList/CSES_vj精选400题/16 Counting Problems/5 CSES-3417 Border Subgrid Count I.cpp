//卡常：ll->int->short减少内存访问开销，字符串整行读入
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using db=double;
using i128=__int128;
using pii=pair<int,int>;
const int N=3000+5,mod=1e9+7;
const ll INF=1LL<<62;
const double eps=1e-9,pi=2*acos(0);
int n,k;
short a[N][N],b[N][N];//a[i][j](b):以(i,j)为左上(右下)角，向右(左)、向下(上)连续同色长度的最小值
int tr[N],head[N],nxt[N];//tr维护当前对角线上仍然有效的左上角数量,head[t]表示在位置t失效的左上角链表的头节点(nxt是下一个)
ll ans[26];
char c[N][N];
void add(int x,int v,int len){
    for(;x<=len;x+=x&-x)tr[x]+=v;
}
int query(int x){
    int r=0;
    for(;x;x-=x&-x)r+=tr[x];
    return r;
}
void cal(int x,int y){//(x,y)开始处理对角线
    int len=n-max(x,y)+1,cnt=0;//失败位置数cnt
    fill(tr,tr+len+1,0);
    fill(head,head+len+1,0);
    for(int j=1;j<=len;++j){
        int u=x+j-1,v=y+j-1;
        for(int i=head[j];i;i=nxt[i])add(i,1,len),++cnt;//标记失效位置
        int t=j+a[u][v];//记录当前位置失效时间
        if(t<=len){
            nxt[j]=head[t];
            head[t]=j;
        }
        int w=b[u][v];//可能的左上角数量
        if(w==1)++ans[c[u][v]-'A'];
        else ans[c[u][v]-'A']+=w-cnt+query(j-w);
    }
}
void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;++i){
        string s;cin>>s;
        copy(s.begin(),s.end(),c[i]+1);
    }
    vector<int>h(n+2);//维护每列纵向连续同色的长度
    for(int i=1;i<=n;++i){//预处理向左/向上的连续同色长度
        int w=0;
        for(int j=1;j<=n;++j){
            if(c[i][j]==c[i][j-1])++w;
            else w=1;
            if(c[i][j]==c[i-1][j])++h[j];
            else h[j]=1;
            b[i][j]=min(w,h[j]);
        }
    }
    fill(h.begin(),h.end(),0);
    for(int i=n;i>=1;--i){//预处理向右/向下的连续同色长度
        int w=0;
        for(int j=n;j>=1;--j){
            if(c[i][j]==c[i][j+1])++w;
            else w=1;
            if(c[i][j]==c[i+1][j])++h[j];
            else h[j]=1;
            a[i][j]=min(w,h[j]);
        }
    }//接下来枚举对角线
    for(int i=1;i<=n;++i)cal(i,1);
    for(int j=2;j<=n;++j)cal(1,j);
    for(int i=0;i<k;++i)cout<<ans[i]<<'\n';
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