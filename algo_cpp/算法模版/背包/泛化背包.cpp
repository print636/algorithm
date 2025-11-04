#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 105;
int n,m;

struct edge{
    int v,next;
}e[N<<1];

int head[N];
int cnt = -1;
void insert(int u,int v){
    e[++cnt].v = v;
    e[cnt].next = head[u];
    head[u] = cnt;
}

ll dp[200005];

struct node{
    ll a,b,c; 
}aa[N];

int main(){
    cin >> m >> n;
    for(int i = 1;i <= n;i++){
        cin >> aa[i].a;
    }
    for(int i = 1;i <= n;i++){
       cin >> aa[i].b;
    }
    for(int i = 1;i <= n;i++){
       cin >> aa[i].c;
    }

    sort(aa+1,aa+1+n,[&](node a,node b){
        return (ll)a.c * (ll)b.b < (ll)b.c * (ll)a.b;
    });

    memset(dp,-inf,sizeof(dp));
    dp[0] = 0;
    
    for(int i = 1;i <= n;i++){
        for(int j = m;j >= aa[i].c;j--){
            dp[j] = max(dp[j], dp[j-aa[i].c] + aa[i].a - j * aa[i].b);  //j为已经花的时长
        }
    }
    ll ans = 0;
    for(int i = 1; i <= m; i++){
        ans = max(ans,dp[i]);
    }
    cout << ans << endl;
    
    return 0;

}