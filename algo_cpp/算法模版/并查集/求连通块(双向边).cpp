#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 205;
int p[10005];
//利用并查集，用数组表示每个点的父节点，然后遍历，如果父节点等于自身，则加一

int find(int x){
    if (p[x] == x) return x;
    return p[x] = find(p[x]);
}

int main(){
    int n,m;
    int x,y;
    cin >> n >> m;
    for(int i = 1;i <= n;i++){
        p[i] = i;
    }

    for(int i = 1; i <= m; i++){
        scanf("%d%d", &x, &y);
        p[find(x)] = find(y);
    }

    int cnt = 0;
    for(int i = 1; i <= n; i++){
        if(p[i] == i) cnt++;
    }
    printf("%d", cnt);
    return 0;
}