
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 2e5 + 10;
const int M = 2e5 + 10;
int n,m;
vector<int> e[N];

int dfn[N],low[N],tim;
int cut[N],root;
int ans1 = 0;

int ans2 = 0;

void tarjan(int x){
    dfn[x] = low[x] = ++tim;

    if(!e[x].size()){
        ans2++;
        return;
    }

    int child = 0;
    for(int y : e[x]){
        if(!dfn[y]){
            tarjan(y);

            low[x] = min(low[x],low[y]);

            if(low[y] >= dfn[x]){
                child++;
                if(x != root || child > 1){
                    cut[x] = 1;
                }
                ans2++;
            }
        }
        else{
            low[x] = min(low[x],dfn[y]);
        }
    }
}

int dfn2[N],low2[N],tim2;
int ans3,ans4;
struct edge{
    int to,next;
}e2[N];

int head[N];
int cnt = 1;

void add(int u,int v){
    e2[++cnt].to = v;
    e2[cnt].next = head[u];
    head[u] = cnt;
}

void tarjan2(int x, int in_edge){
    dfn2[x] = low2[x] = ++tim2;

    for(int i = head[x]; i; i = e2[i].next){
        int y = e2[i].to;
        if(!dfn2[y]){
            tarjan2(y,i);
            low2[x] = min(low2[x],low2[y]);

            if(low2[y] > dfn2[x]){
                ans3++;
            }
        }
        else if(i != (in_edge^1)){
            low2[x] = min(low2[x],dfn2[y]);
        }
    }

    if(low2[x] == dfn2[x]){
        ans4++;
    }
        
    
}

int main(){
    int n,m;
    cin >> n >> m;
    for(int i = 1; i <= m; i++){
        int u,v;
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
        add(u,v);
        add(v,u);
    }

    for(root = 1; root <= n; root++){
        if(!dfn[root]){
            tarjan(root);
        }
    }

    for(int i = 1; i <= n; i++){
        if(!dfn2[i]){
            tarjan2(i,0);
        }
    }

    for(int i = 1; i <= n; i++){
        if(cut[i]){
            ans1++;
        }
    }

    cout << ans1 << " " << ans2 << " " << ans3 << " " << ans4 << endl;

    return 0;


}

