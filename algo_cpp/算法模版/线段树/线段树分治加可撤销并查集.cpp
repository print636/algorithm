#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,m,k;
const int N = 501010;
int a[N],b[N];
int vis[N];
int da;

int fa[N],dep[N],top;
struct node{
    int x,y,tim,dep;
} stk[N];

//sm的AI代码,自动给我写路径压缩害我找2个小时
int find(int x){
    return fa[x] == x ? x : find(fa[x]);
}

void merge(int x,int y,int tim){
    int rx = find(x),ry = find(y);
    if(rx == ry) return;
    if(dep[rx] > dep[ry]) swap(rx,ry);
    //记录加边操作
    stk[++top] = {rx,ry,tim,dep[ry]};
    fa[rx] = ry;
    if(dep[rx] == dep[ry]) dep[ry]++;
    vis[rx] -= vis[ry];
}
/* 
void undo(){
    if(!top){
        cout << "-1" << endl;
        return;
    }
    int x = stk[top].first,y = stk[top].second;
    top--;
    fa[x] = x;
    vis[x] += vis[y];
    siz[y] -= siz[x];
} */

vector<pair<int,int>> t[4 * N];

void update(int u, int l, int r, int L, int R, pair<int,int> x){
    if(L <= l && r <= R){
        t[u].push_back(x);
        return;
    }
    int mid = (l + r) >> 1;
    if(L <= mid) update(u << 1, l, mid, L, R, x);
    if(R >= mid + 1) update(u << 1 | 1, mid + 1, r, L, R, x);
}



void solve(int u, int l, int r){
    for(auto v : t[u]){
        merge(v.first,v.second,u);
    }
    if(l == r){
        vis[find(1)]++;
    }
    else{
        int mid = (l + r) >> 1;
        solve(u << 1, l, mid);
        solve(u << 1 | 1, mid + 1, r);
    }
    while(stk[top].tim == u){
        int x = stk[top].x,y = stk[top].y;
        vis[x] += vis[y];
        fa[x] = x;
        dep[y] = stk[top].dep;
        top--;
    }

}


int main(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        cin >> a[i] >> b[i];
        da = max(da,b[i]);
    }

    for(int i = 1; i <= m; i++){
        int x,y;
        cin >> x >> y;
        int l = max(a[x],a[y]);
        int r = min(b[x],b[y]);
        if(l <= r){
            update(1,1,da,l,r,{x,y});
        }
    }

    for(int i = 1; i <= n; i++){
        fa[i] = i;
    }


    solve(1,1,da);
    
    for(int i = 1; i <= n; i++){
        if(vis[i]){
            cout << i << " ";
        }
    }


    return 0;
}