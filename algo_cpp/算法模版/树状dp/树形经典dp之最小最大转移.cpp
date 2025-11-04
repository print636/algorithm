/*
解决：
1.取过根节点子树同加或减1最后全变为0的最小操作数

*/

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100005;
ll n,ans = 0,cnt = 0;

ll add[N],sub[N],w[N];
vector<ll> g[N]; //储存树

void dfs (ll u,ll fa){
    for(auto i:g[u]){
        if(i != fa){
            dfs(i,u);
            add[u] = max(add[u],add[i]);
            sub[u] = max(sub[u],sub[i]);
        }
    }
    ll k = w[u] + add[u] - sub[u];
    if(k > 0) sub[u] += k;
    else add[u] += -k;
}

int main(){
    cin >> n;
    for(int i = 1; i < n; i++){
        int x,y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    for(int i = 1; i <= n; i++){
        cin >> w[i];
    }
    dfs(1,0);
    cout << add[1] + sub[1] << endl;
    return 0;
}