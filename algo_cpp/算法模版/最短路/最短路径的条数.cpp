#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 1000005;
const int mod = 100003;
int n,m,s;

int head[N];
struct edge{
    int v,w,next;
}e[N*4];

priority_queue<pair<int,int>>q; //前者是负的最短长（小根堆麻烦，直接负的），后者编号

int cnt = 0;
void insert(int u,int v,int w){
    e[++cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt;
}

int dp[N]; //节点u到原点s的最小距离
int vis[N]; 
int js[N]; //最短路径的方案数

int pre[N]; //记录最短路径中节点u的前驱节点

void dijkstra(int s){
    memset(dp,inf,sizeof(dp));
    dp[s] = 0; q.emplace(0,s);
    js[1] = 1;
    while(!q.empty()){
        auto t = q.top();q.pop();
        int u = t.second;
        if(vis[u]) continue;
        vis[u] = 1;
        for(int i = head[u]; i; i = e[i].next){
            int v = e[i].v,w = e[i].w;

            if(dp[u] + w == dp[v]){
                js[v] = (js[u] + js[v]) % mod;
                continue;
            }

            if(dp[v] > dp[u] + w){
                dp[v] = dp[u] + w;
                pre[v] = u;
                js[v] = js[u]; 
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


int main(){
    cin >> n >> m;
    for(int i = 1; i <= m; i++){
        int u,v;
        scanf("%d%d", &u, &v);
        insert(u,v,1);
        insert(v,u,1);
    }
    dijkstra(1);
    
    for(int i = 1; i <= n; i++){
        printf("%d\n", js[i]);
    }

    return 0;
}
