//时间复杂度：n * m2
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 5000;
const int M = 100000;
ll n,m,S,T;
ll u[N], v[N];
//切一刀使网络断流
//割的容量:c（s，t）表示s到t的出边容量
//最小割使c(s,t)最小,即求最大流
//最大流最小割定理 f(s,t)max = c(s,t)min
//问题:
//1.求最小割
//2.求最小割的划分
//3.求最小边的最少步数

struct edge{
    ll v,w,next;
}e[M];
int cnt = 1;
int head[N];
void insert(int u, int v, int w){
    e[++cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt;
}

int d[N];
//对点分层，找增广路
bool bfs(){
    memset(d,0,sizeof(d));
    queue<int> q;
    q.push(S); d[S] = 1;
    while(!q.empty()){
        int u = q.front(); q.pop();
        for(int i = head[u]; i; i = e[i].next){
            int v = e[i].v;
            if(d[v] == 0 && e[i].w){
                d[v] = d[u] + 1;
                q.push(v);
                if(v == T) return true;
            }
        }
    }
    return false;
}

//多路增广
int cur[N];
ll dfs(int u, ll mf){
    if(u == T) return mf;
    ll sum = 0;
    for(int i = cur[u];i; i = e[i].next){
        cur[u] = i;
        int v = e[i].v;
        if(d[v] == d[u] + 1 && e[i].w){
            ll f = dfs(v,min(mf, e[i].w));
            e[i].w -= f;
            e[i^1].w += f;
            sum += f;
            mf -= f;
            if(mf == 0) break;
        }
    }
    if(sum == 0) d[u] = 0;
    return sum;
}

//累加可行流
ll dinic(){
    ll flow = 0;
    while(bfs()){
        memcpy(cur,head,sizeof(head));
        flow += dfs(S, inf);
    }
    return flow;
}

int vis[N];
void mincut(int u){
    vis[u] = 1;
    for(int i = head[u]; i; i = e[i].next){
        int v = e[i].v;
        if(!vis[v] && e[i].w) mincut(v);
    }
}

int main(){

    //求最小割
    scanf("%lld%lld", &n, &m);
    S = 1, T = n;
    for(int i = 1; i <= m; i++){
        int w;
        scanf("%lld%lld%d", &u[i], &v[i], &w);
        insert(u[i], v[i], w);
        insert(v[i], u[i], 0);
    }
    printf("%lld\n", dinic());

    //求最小割的划分
    
    mincut(S);
    for(int i = 1; i <= n; i++){
        if(vis[i]) printf("%d ", i);
    }
    puts("");

    for(int i = 1; i <= n; i++){
        if(!vis[i]) printf("%d ", i);
    }
    puts("");

    //最小割的最少边数
    cnt = 1;
    memset(head,0,sizeof(head));
    for(int i = 1; i<= m; i++){
        insert(u[i], v[i], 1); //把边权作为1,这样得出的最大流即为边数
        insert(v[i], u[i], 0);
    }
    printf("%lld\n", dinic());
    return 0;
}


