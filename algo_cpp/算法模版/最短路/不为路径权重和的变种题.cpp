#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 100005;
int n,m,s;

int head[N] = {0};
struct edge{
    int v,w,next;
}e[N<<1];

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

int pre[N]; //记录最短路径中节点u的前驱节点


//求路径中权值最大边的最小值
void dijkstra(int s){
    memset(dp,inf,sizeof(dp));
    dp[s] = 0; q.emplace(0,s);
    while(!q.empty()){
        auto t = q.top();q.pop();
        int u = t.second;
        if(vis[u]) continue;
        vis[u] = 1;
        for(int i = head[u]; i; i = e[i].next){
            int v = e[i].v,w = e[i].w;
            int k = max(dp[u], w);
            if(k < dp[v]){
                dp[v] = k;
                q.push(make_pair(-k,v));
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
    int t;
    cin >> n >> m >> s >> t;
    for(int i = 1; i <= m; i++){
        int u,v,w;
        cin >> u >> v >> w;
        insert(u,v,w);
        insert(v,u,w);
    }

    dijkstra(s);
    cout << dp[t] << endl;

    return 0;
}