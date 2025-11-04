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


int main(){
    cin >> n >> m >> s;
    for(int i = 1; i <= m; i++){
        int u,v,w;
        cin >> u >> v >> w;
        insert(u,v,w);
    }

    dijkstra(s);

    for(int i = 1; i <= n; i++){
        if(dp[i] == inf){
            printf("2147483647 ");
            continue;
        } 
        printf("%d ",dp[i]);
    }

    return 0;
}





/*
//重边去重版本

#include <bits/stdc++.h>
using namespace std;
int f[2501][2501],d[2501],vis[2501];
int main()
{
   int n,m,x,y,z,i,j;
   memset(f,0x3f3f3f3f,sizeof(f));  //邻接矩阵初始化最大值 
   cin>>n>>m;
   for (i=1;i<=m;i++)
   {
	cin>>x>>y>>z;
	f[x][y]=f[y][x]=min(z,f[x][y]); //输入&存储&判重 
   }
   for (i=1;i<=n;i++)               //经典Dijkstra模板,起点为1 
   d[i]=f[1][i];
   memset(vis,0,sizeof(vis));
   vis[1]=1;
   d[1]=0;
   for (i=1;i<n;i++)
   {
	    int minn=0x3f3f3f3f;
	    int k=0;
	    for (j=1;j<=n;j++)
	        if ((!vis[j])&&(d[j]<minn))
	        {
		     minn=d[j];
	         k=j;
	        }
	    if (!k) break;
	      vis[k]=1;
	    for (j=1;j<=n;j++)
	      d[j]=min(c[j],d[k]+f[k][j]);
   } 

   cout<<c[n];                      //因为是1~n所以输出c[n]
}

*/