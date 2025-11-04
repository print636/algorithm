#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 5000;
const int M = 100000;
int n,m,S,T;
int u[N], v[N];

//为了退流,反向边初始为0，容量每次+f
//为了退费，反向边初始费用为-w,花费+f * (-w);

int head[N];
struct edge{
    ll v,c,w,next;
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

int d[N];
int mf[N];
bool spfa(){
    memset(d,inf, sizeof(d));
    memset(mf,0,sizeof(mf));
    queue<int> q; q.push(S);
    d[S] = 0, mf[S] = inf, vis[S] = 1;
    while(!q.empty()){
        int u = q.front(), q.pop();
        vis[u] = 0;
        for(int i = head[u]; i; i = e[i].next){
            int v = e[i].v,c=e[i].c, w= e[i].w;
            if(d[v] > d[u] + w && c){
                d[v] = d[u] + w;
                mf[v] = min(mf[u],c);
                pre[v] = i;
                if(vis[v]){
                    q.push(v); vis[v] = 1;
                }
            }
        }
    }
    return mf[T] > 0;
}

void Ek(){
    while(spfa()){
        for(int v = T; v != S;){
            int i = pre[v];
            e[i].c -= mf[T];
            e[i^1].c += mf[T];
            v = e[i^1].v;
        }
        flow = mf[T];
        cost += mf[T] * d[T];
    }
}

int main(){
    scanf("%d%d%d%d", &n, &m, &S, &T);
    int a,b,c,d;

}