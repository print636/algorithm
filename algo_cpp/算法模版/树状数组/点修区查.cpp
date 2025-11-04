#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 500005;
int n,m,s[N];

int lowbit(int x){
    return x & (-x);
}

void change(int x, int k){
    while(x <= n) s[x] += k, x += lowbit(x);
}

int query(int x){
    int ret = 0;
    while(x) ret += s[x], x -= lowbit(x);
    return ret;
}

int main(){
    cin >> n >> m;
    int op,x, y;
    for(int i  =1; i <= n; i++){
        scanf("%d", &y), change(i, y);
    }
    for(int i = 1; i <= m; i++){
        scanf("%d%d%d", &op, &x, &y);
        if(op == 1) change(x, y);
        else printf("%d\n", query(y)-query(x-1));
    }
    
    
   
    return 0;

}