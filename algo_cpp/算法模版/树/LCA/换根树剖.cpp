#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int long long
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 100005;
int n,m,s,a,b;
vector<int> g[N];
int fa[N],dep[N],son[N],sz[N];
ll w[N];
int top[N];
int id[N];
ll nw[N];
int cnt;

//树状数组
struct BIT{
    ll c[N];

    void add(int x,int v){
        for(int i = x; i <= n; i += i & -i) c[i] += v;
    }

    ll query(int x){
        ll res = 0;
        for(int i = x; i; i -= i & -i) res += c[i];
        return res;
    }
}c1,c2;

void dfs1(int u,int f){
    fa[u] = f;
    dep[u] = dep[f] + 1;
    sz[u] = 1;
    for(auto v:g[u]){
        if(v == f) continue;
        dfs1(v,u);
        sz[u] += sz[v];
        if(sz[v] > sz[son[u]]) son[u] = v;
    }
}

void dfs2(int u,int t){
    id[u] = ++cnt;
    nw[cnt] = w[u];

    top[u] = t;
    if(son[u]) dfs2(son[u],t);
    for(auto v:g[u]){
        if(v == fa[u] || v == son[u]) continue;
        dfs2(v,v);
    }
}

int lca(int u,int v){
    while(top[u] != top[v]){
        if(dep[top[u]] < dep[top[v]]) swap(u,v);
        u = fa[top[u]];
    }
    return dep[u] < dep[v] ? u : v;
}

//已知root,v求root,v路径上v的儿子s(为了差分),改变v的子树（新的）即为：改变整个树和s的子树（旧的）
//当v为root,v的公共祖先时调用
int find(int u, int v){
    while(top[u] != top[v]){
        if(dep[top[u]] < dep[top[v]]) swap(u,v);
        if(fa[top[u]] == v) return top[u];
        u = fa[top[u]];
    }
    if(dep[u] < dep[v]) swap(u,v);

    return son[v];
}

int LCA ( int x , int y , int root) {
    if ( dep[ x ] > dep[ y ] ) swap ( x , y ) ;
    if ( lca ( x , y ) == x ) {
        if ( id[ root ] >= id[ y ] && id[ root ] <= id[ y ] + sz[ y ] - 1 ) return y ;
        if ( lca ( x , root ) == x ) return lca ( y , root ) ;
        return x ;
    }
    if ( id[ root ] >= id[ x ] && id[ root ] <= id[ x ] + sz[ x ] - 1 ) return x ;
    if ( id[ root ] >= id[ y ] && id[ root ] <= id[ y ] + sz[ y ] - 1 ) return y ;
    if ( ( lca ( x , root ) == root && lca ( x , y ) == lca ( y , root ) ) || ( lca ( y , root ) == root && lca ( x , y ) == lca ( x , root ) ) ) return root ;
    if ( lca ( x , root ) == lca ( y , root ) ) return lca ( x , y ) ;
    if ( lca ( x , y ) != lca ( x , root ) ) return lca ( x , root ) ;
    return lca ( y , root ) ;
}

signed main(){

    cin >> n >> m;
    s = 1;

    for(int i = 1; i <= n; i++){
        cin >> w[i];   
    }

    for(int i = 1; i < n; i++){
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    dfs1(1,0);
    dfs2(1,1);

    for(int i = 1; i <= n; i++){
        ll x = nw[i];
        c1.add(i,x),c1.add(i+1,-x);
        c2.add(i,x*(i-1)),c2.add(i+1,-x*i);
    }

    
    while(m--){
        int opt;
        cin >> opt;
        if(opt == 1){
            int newroot;
            cin >> newroot;
            s = newroot;
        }
        else if(opt == 2){
            int u,v,x;
            int reallca;
            cin >> u >> v >> x;
            /* int lca1 = lca(u,v);
            int lca2 = lca(u,s);
            int lca3 = lca(v,s);
            if(dep[lca1] >= dep[lca2] && dep[lca1] >= dep[lca3]){
                reallca = lca1;
            }
            else if(dep[lca2] >= dep[lca3] && dep[lca2] >= dep[lca1]){
                reallca = lca2;
            }
            else if(dep[lca3] >= dep[lca2] && dep[lca3] >= dep[lca1]){
                reallca = lca3;
            } */
            reallca = LCA(u,v,s);
            
            int lcalca = lca(s,reallca);
            if(lcalca != reallca){
                int idd = id[reallca];
                c1.add(idd,x),c1.add(idd+sz[reallca],-x);
                c2.add(idd,x*(idd-1)),c2.add(idd+sz[reallca],-x*(idd+sz[reallca]-1));
            }
            else{
                if(lcalca == s){
                    c1.add(1,x);
                }
                else{
                    int nextson = find(s,reallca); 
                    c1.add(1,x);
                    c1.add(id[nextson],-x),c1.add(id[nextson]+sz[nextson],x);
                    c2.add(id[nextson],-x*(id[nextson]-1)),c2.add(id[nextson]+sz[nextson],x*(id[nextson]+sz[nextson]-1));
                }
                
            }
            
        }
        else if(opt == 3){
            int v;
            cin >> v;
            ll ans = 0;
            int lcalca = lca(s,v);
            if(lcalca != v){
                ans = c1.query(id[v]+sz[v]-1) * (id[v]+sz[v]-1) - c2.query(id[v]+sz[v]-1) - (c1.query(id[v]-1) * (id[v]-1) - c2.query(id[v]-1));
            }
            else{
                if(lcalca == s){
                    ans = c1.query(n) * n - c2.query(n) - (c1.query(0) * 0 - c2.query(0));
                }
                else{
                    int nextson = find(s,v); 
                    ans = c1.query(n) * n - c2.query(n) - (c1.query(0) * 0 - c2.query(0))
                    - (c1.query(id[nextson]+sz[nextson]-1) * (id[nextson]+sz[nextson]-1) - c2.query(id[nextson]+sz[nextson]-1) - (c1.query(id[nextson]-1) * (id[nextson]-1) - c2.query(id[nextson]-1)));
                }
                
            }
            
            cout << ans << endl;
        }

    }
    

    return 0;
}