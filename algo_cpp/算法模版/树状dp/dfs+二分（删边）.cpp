#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int N = 100005;
const ll mod = 1e9+7;
int n,k;
int a[N];
int cnt; //记录切掉后满足条件的块数
vector<int>g[N];
int dfs(int u,int fa, int mid){
    int siz = 1;
    for(auto v:g[u]){
        if(v == fa) continue;
        siz += dfs(v,u,mid);
    }
    if(siz >= mid){
        cnt++;
        return 0; //切掉了大小为0了
    }
    return siz; //没切掉就返回大小
};


int main(){
    int tt;
    cin >> tt;
    while(tt--){
        cin >> n >> k;
        for(int i = 1; i <= n; i++){
            g[i].clear();
        }
        for(int i = 1; i <= n-1; i++){
            int x,y;
            cin >> x >> y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        int l = 1,r = n;
        int ans = 0;
        while(l <= r){
            cnt = 0;
            int mid = (l + r) >> 1;

            dfs(1,0,mid);
            if(cnt >= k+1){
                ans = mid;
                l = mid + 1;
            }
            else{
                r = mid - 1;
            }
        }
        cout << ans << endl;
    }
    return 0;
}