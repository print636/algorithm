//复杂度：n* m2;

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 5000;
const int M = 100000;
ll n,m;
int S,T;

int head[N];
struct edge{
    ll v,w,next;
}e[M];

//链式前向星
int cnt = 1; //从2,3开始配对
void insert(ll u, ll v, ll w){
    cnt++;
    e[cnt].v = v;
    e[cnt].w = w;
    e[cnt].next = head[u];
    head[u] = cnt;
}

//找增广路
ll mf[N], pre[N];
bool bfs(){
    memset(mf,0,sizeof(mf));
    queue<int> q;
    q.push(S); mf[S] = inf;
    while(!q.empty()){
        int u = q.front(); q.pop();
        for(int i = head[u]; i; i = e[i].next){
            ll v = e[i].v;
            if(mf[v] == 0 && e[i].w){
                mf[v] = min(mf[u],e[i].w);
                pre[v] = i;
                q.push(v);
                if(v == T) return true;
            }
        }
    }
    return false;
}


//累加可行流
ll EK(){
    ll flow = 0;
    while(bfs()){
        ll v = T;
        while(v != S){
            ll i = pre[v];
            e[i].w -= mf[T]; //正边减掉
            e[i^1].w += mf[T]; //反边加
            v = e[i].v;
            v = e[i^1].v;
        }
        flow += mf[T];
    }
    return flow;
}

int main(){

    cin >> n >> m >> S >> T;
    for(int i = 1; i <= m; i++){
        ll u,v,w;
        cin >> u >> v >> w;
        insert(u,v,w);
        insert(v,u,0);
    }

    cout << EK() << endl;
    return 0;
}