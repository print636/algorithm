//n的平方做法（稠密图）：

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 5005;
int n,m;
int head[N] = {0};
struct edge{
    int v,w,next;
}e[400005];
//链式前向星
int cnt;
void insert(int u, int v, int w){
    cnt++;
    e[cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt;
}

int dis[N];
bool vis[N];
int cnt2;
ll ans;

bool prim(int s){
    for(int i = 0; i <= n; i++) dis[i] = inf;
    dis[s] = 0;
    for(int i = 1; i <= n; i++){
        int u = 0;  //开始的哨兵
        for(int j = 1; j <= n; j++){
            if(!vis[j] && dis[j] < dis[u]) u = j;
        }
        vis[u] = 1;
        ans += dis[u];
        if(dis[u] != inf) cnt2++;
        for(int j = head[u]; j; j = e[j].next){
            int v = e[j].v, w = e[j].w;
            if(dis[v] > w) dis[v] = w;
        }
    }
    return cnt2 == n; //判断是否可以生成
}
int main(){


    return 0;
}

//优先队列维护（稀疏图）m*logm

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 5005;
int n,m;
int head[N] = {0};
struct edge{
    int v,w,next;
}e[400005];
//链式前向星
int cnt;
void insert(int u, int v, int w){
    cnt++;
    e[cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt;
}

int dis[N];
bool vis[N];
int cnt2;
ll ans;
priority_queue<pair<int,int>> q;

bool prim(int s){
    for(int i = 0; i <= n; i++) dis[i] = inf;
    dis[s] = 0;
    q.push({0,s});
    while(!q.empty()){
        int u = q.top().second;
        q.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        ans += dis[u]; cnt2++;
        for(int j = head[u]; j; j = e[j].next){
            int v = e[j].v, w = e[j].w;
            if(dis[v] > w){
                dis[v] = w;
                q.push({-dis[v],v});
            }
        }
    }

    return cnt2 == n;
}

int main(){


    return 0;
}
