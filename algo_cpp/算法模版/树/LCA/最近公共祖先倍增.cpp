#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 500005;
int a[N];
int n,m,s;
int dep[N]; //第n个节点的深度
int fa[N][21]; //第n个节点的第2^n次祖先

int head[N],to[N<<1],nxt[N<<1],cnt;

void add(int u,int v){
   to[++cnt] = v;
   nxt[cnt] = head[u];
   head[u] = cnt;
}

void dfs(int u, int father){
   dep[u] = dep[father] + 1;
   fa[u][0] = father;
   for(int i = 1;i < 20;i++){
       fa[u][i] = fa[fa[u][i-1]][i-1];
   }
   
   for(int i = head[u];i;i = nxt[i]){
       int v = to[i];
       if(v != father){
           dfs(v,u);
       }
   }
}

int lca(int u, int v){
   if(dep[u] < dep[v]) swap(u,v);

   for(int i = 19;i >= 0;i--){
      if(dep[fa[u][i]] >= dep[v]) u = fa[u][i];
   }
   
   if(u == v) return u;

   for(int i = 19;i >= 0;i--){
      if(fa[u][i] != fa[v][i]){
         u = fa[u][i];
         v = fa[v][i];
      }
   }
   return fa[u][0];
}


int main(){
   cin >> n >> m >> s;
   for(int i = 1; i <= n-1; i++){
      int a,b;
      cin >> a >> b;
      add(a,b);
      add(b,a);
   }
   dfs(s,0);

   for(int i = 1;i <= m;i++){
      int a,b;
      cin >> a >> b;
      cout << lca(a,b) << endl;
   }

   return 0;
}