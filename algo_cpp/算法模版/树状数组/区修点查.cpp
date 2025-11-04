#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 10000005;
int n,m,s[N];
int a[N];

int lowbit(int x){
    return x & (-x);
}

void change(int x, int k){
    while(x <= n) s[x] += k, x += lowbit(x);
}

//查x的前缀和
int query(int x){
    int ret = 0;
    while(x) ret += s[x], x -= lowbit(x);
    return ret;
}

int main(){
    cin >> n >> m;
    for(int i = 1; i <= m; i++){
        int op;
        cin >> op;
        if(op == 0){
            int x,y;
            cin >> x >> y;
            change(x,1), change(y+1,-1);
        }
        else{
            int x;
            cin >> x;
            printf("%d\n", query(x));
        }
    }
    
    return 0;

}