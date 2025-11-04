#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 150005;
int n,m,k,s,t;
int head[N] = {0};
struct edge{
    int v,w,next;
}e[10000005];

//前者是负的最短长（小根堆麻烦，直接负的），后者编号

int cnt = 0;
void insert(int u,int v,int w){
    e[++cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt;
}

ll dp[N]; //节点u到原点s的最小距离
int vis[N]; 
int pre[N]; //记录最短路径中节点u的前驱节点

priority_queue<pair<int,int>>q;
void dijkstra(int s){
    memset(dp,inf,sizeof(dp));
     
    dp[s] = 0;
    q.emplace(0,s);
    while(!q.empty()){
        auto t = q.top();q.pop();
        int u = t.second;
        if(vis[u]) continue;
        vis[u] = 1;
        for(int i = head[u]; i; i = e[i].next){
            ll v = e[i].v,w = e[i].w;
            if(dp[v] > dp[u] + w){
                dp[v] = dp[u] + w;
                pre[v] = u;
                q.emplace(-dp[v],v);
            }
        }
    }
}

void dfs_path(int u){
    if(u == s) return;
    dfs_path(pre[u]);
    printf("%d ",u);
}

struct node{
    int u,v,w;
};

vector<node> net;

int main(){
    
    cin >> n >> m >> k >> s >> t;
    s++,t++;
    for(int i = 1; i <= m; i++){
        int a,b,c;
        cin >> a >> b >> c;
        a++,b++;
        for(int j = 0; j <= k; j++){
            insert(a + j * n,b + j * n,c);
            insert(b + j * n,a + j * n,c);
            if(j != k){
                insert(a + j * n,b + (j + 1) * n,0);
                insert(b + j * n,a + (j + 1) * n,0);
            }
        }
    }
    dijkstra(s);
    ll ans = dp[t];
    for(int i = 1; i <= k; i++){
        ans = min(ans,dp[t + i * n]);
    }
    cout << ans << endl;

    return 0;
}




