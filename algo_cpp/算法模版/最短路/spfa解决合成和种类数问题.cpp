#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3fffffff;
const int N = 1005;
int n,m;
int w[N]; //记录开始的值
int f[N]; //记录最终所有药水的最小值
int c[N];
int vis[N];

int head[N];
int tot;
struct edge{
    int a,b,next;
}e[1000005];

void insert(int a, int b, int v){
    e[++tot] = {a,b,head[v]};
    head[v] = tot;
};

vector<int> belong[N]; //记录一种药水能制作哪些药水

void spfa(){
    queue<int> q;
    for(int i = 0; i < n; i++){
        q.push(i);
        f[i] = w[i];
        vis[i] = 1;
    }

    while(!q.empty()){
        int u = q.front();
        q.pop();
        vis[u] = 0;
        //枚举这个点能由哪些药水制作
        for(int i = head[u]; i; i = e[i].next){
            int a = e[i].a,b = e[i].b;
            if(f[u] > f[a] + f[b]){
                f[u] = f[a] + f[b];
                //w[i]改变了说明之前与w[i]有关系的也要改变
                for(auto v : belong[u]){
                    if(vis[v] == 0){
                        vis[v] = 1, q.push(v);
                    }
                }
            }
        }
    }
}


//求种类数
int dfs(int u){
    //防止重复计算或者环
    if(c[u] != 0) return c[u];
    if(f[u] == w[u]) c[u]++;  //自己就是一种
    for(int i = head[u]; i; i = e[i].next){
        int a = e[i].a, b = e[i].b;
        //注意为什么不能直接写c[u] = dfs(a) + dfs(b);
        //因为需要记忆化
        if(f[u] == f[a] + f[b]){
            c[a] = dfs(a);
            c[b] = dfs(b);
            c[u] += c[a] * c[b];
        }
    }
    return c[u];
}

int main(){
    cin >> n;
    for(int i = 0; i < n; i++){
        cin >> w[i];
    }
    
    int A,B,C;
    while(scanf("%d%d%d",&A,&B,&C)!=EOF){
        insert(A,B,C);
        belong[A].push_back(C);
        belong[B].push_back(C);
    }

    spfa();    
    dfs(0);


    cout << f[0] << " " << c[0] << endl;

    return 0;
}