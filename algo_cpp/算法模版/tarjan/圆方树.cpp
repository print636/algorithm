
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 2e5 + 10;
const int M = 6e5 + 10;

int dfn[N];
int low[N];
int isinstack[N];
stack<int> st;
int times = 0;
int tot;
vector<int> g[N], g2[N];

void tarjan(int x){
    dfn[x] = low[x] = ++times;
    isinstack[x] = 1;
    st.push(x);
    for(auto& i : g[x]){
        if(dfn[i] == 0){
            tarjan(i);
            //继承更晚的节点
            low[x] = min(low[x],low[i]);
            if(dfn[x] == low[i]){
                g2[++tot].push_back(x),g2[x].push_back(tot);
                while(st.top() != i){
                    int tp = st.top();
                    st.pop();
                    isinstack[tp] = 0;
                    g2[tot].push_back(tp),g2[tp].push_back(tot);
                }
                g2[tot].push_back(i),g2[i].push_back(tot);
                st.pop();
            }
        }
        else if(isinstack[i] == 1){
            //继承完之后还要看看自己是否可以连更早的
            low[x] = min(low[x],dfn[i]);
        }
    }

}

int fa[N];
int in[N];
int out[N];
int tt = 0;

void dfs(int x,int f){
    in[x] = ++tt;
    fa[x] = f;
    for(auto& i : g2[x]){
        if(i != f){
            dfs(i,x);
        }
    }
    out[x] = tt;
}

int main(){
    int n,m,a;
    cin >> n >> m >> a;
    tot = n;
    for(int i = 1; i <= m; i++){
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int i = 1; i <= n; i++){
        if(dfn[i] == 0){
            tarjan(i);
        }
    }

    dfs(a,0);
    out[0] = tot;


    int q;
    cin >> q;
    while(q--){
        int u,v;
        cin >> u >> v;
        int d = fa[u];
        if(in[d] <= in[v] && in[v] <= out[d]){
            cout << "Yes" << endl;
        }
        else{
            cout << "No" << endl;
        }

    }


    return 0;
}

