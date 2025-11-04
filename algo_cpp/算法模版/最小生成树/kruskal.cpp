//m * logm

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 5005;
int fa[N];
int n,m,x,y,z;
ll ans;
int c;
struct node{
    int x,y;
}nodes[N];

struct edge{
    int u,v,w;
}e[4400000];

bool cmp(edge a, edge b){
    return a.w < b.w;
}

int find(int x){
    if(fa[x] == x) return x;
    return fa[x] = find(fa[x]);
}

int cnt;
bool kruskal(){
    sort(e, e + m, cmp);
    for(int i = 1; i <= n; i++) fa[i] = i;
    for(int i = 0; i < m; i++){
        int fu = find(e[i].u);
        int fv = find(e[i].v);
        if(fu == fv){
            continue;
        }
        ans += e[i].w;
        fa[fu] = fv;
        cnt++;
    }
    return cnt == n - 1;
}

int xy(int x1, int x2, int y1, int y2){
    return (x1-x2)*(x1-x2) + (y1-y2)*(y1-y2);
}

int main(){
    cin >> n >> c;
    for(int i = 1; i <= n; i++){
        cin >> nodes[i].x >> nodes[i].y;
    }

    for(int i = 1; i <= n; i++){
        for(int j = i+1; j <= n; j++){
            int dist = xy(nodes[i].x, nodes[j].x, nodes[i].y, nodes[j].y);
            if(dist >= c){
                e[m].u = i; e[m].v = j; e[m].w = dist;
                m++;
            }
        }
    }
    bool flag = kruskal();
    if(!flag){
        cout << "-1" << endl;
        return 0;
    }
    cout << ans << endl;
    
    return 0;
}