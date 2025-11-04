#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
#define inf 0x3fffffff
const int N = 2e5 + 10;
const int mod = 10007;
int n,m,k;
vector<int> g[N];
vector<int> depth[N];
int fa[N];
int dp[N][2];  //i节点取或不取的最大值
int w[N];
int maxdep = 0;

void dfs(int u, int dep){
    depth[dep].push_back(u);
    maxdep = max(maxdep, dep);
    for(auto x : g[u]){
        dfs(x, dep+1);
    }
}

int main(){
    cin >> n;
    for(int i = 2; i <= n; i++){
        int x;
        cin >> x;
        g[x].push_back(i);
        fa[i] = x;
    }
    //把节点按层分类
    dfs(1,1);
    for(int i = 1; i <= n; i++){
        cin >> w[i];
    }
    //每层三种状态:不选的最大值，选的最大值，该层中除去最大值节点的兄弟节点剩余节点的最大值
    int state[3] = {0}; 
    for(int i = maxdep; i >= 1; i--){
        //该层不选
        for(auto j : depth[i]){
            dp[j][1] = max(dp[state[0]][1], dp[state[1]][0]);
        }
        //该层选
        for(auto j : depth[i]){
            if(fa[state[1]] == j){
                dp[j][0] = w[j] + max(dp[state[0]][1], dp[state[2]][0]);
            }
            else{
                dp[j][0] = w[j] + max(dp[state[0]][1], dp[state[1]][0]);
            }
        }
        //更新完该层的数值之后就要为上一层做准备了
        //也就是更新state
        memset(state,0,sizeof(state));
        for(auto j : depth[i]){
            if(dp[state[0]][1] < dp[j][1]){
                state[0] = j;
            } 
            if(dp[state[1]][0] < dp[j][0]){
                state[1] = j;
            }
        }

        //这里必须先更新完state1(最大节点)再来state2
        //否则可能因（局部）的最大值忽略一些点
        for(auto j : depth[i]){
            if(fa[state[1]] != fa[j]){
                if(dp[state[2]][0] < dp[j][0]){
                    state[2] = j;
                }
            }
        }
    }
    /* for(int i = 1; i <= maxdep; i++){
        for(auto x : depth[i]){
            cout << x << " ";
        }
        cout << endl;
    }
    for(int i = 1; i <= n; i++){
        cout << dp[i][1] << " " << dp[i][0] << endl;
    }
    
     */
    cout << max(dp[1][0], dp[1][1]) << endl;
    return 0;
}








