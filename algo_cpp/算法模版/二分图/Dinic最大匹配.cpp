//时间: n^0.5 * m

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 5000;
const int M = 100000;
ll n,m,k,S,T;
ll u[N], v[N];

int mid;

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

//对点分层，找增广路
int d[N];
bool bfs(){
    memset(d,0,sizeof(d));
    queue<int> q;
    q.push(S);
    d[S] = 1;
    while(!q.empty()){
        int u = q.front();
        q.pop();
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

int cur[N];
ll dfs(int u, ll mf){
    if(u == T) return mf;
    ll sum = 0;
    for(int i = cur[u]; i && mf; i = e[i].next){
        int v = e[i].v;
        cur[u] = i; //弧优化
        if(d[v] == d[u] + 1 && e[i].w){
            ll f = dfs(v, min(mf, e[i].w));
            e[i].w -= f;
            e[i^1].w += f;
            sum += f; //累加u的流出流量
            mf -= f;  //减少u的剩余流量
            if(mf == 0) break; //没流量了就结束
        }
    }
    if(sum == 0) d[u] = 0; //优化，走不到汇点
    return sum;
}

ll dinic(){
    ll flow = 0;
    while(bfs()){
        memcpy(cur,head,sizeof(head)); 
        flow += dfs(S,inf);
    }
    return flow;
}

int main(){
    

    return 0;
}