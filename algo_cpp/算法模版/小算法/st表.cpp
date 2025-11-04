#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 100005;
ll f[N][21];
ll n,m;

int main(){

    cin >> n >> m;

    for(int i = 1; i <= n; i++){
        scanf("%lld", &f[i][0]);
    }

    //先枚举长度再枚举起点
    for(int j = 1; (1<<j) <= n; j++){
        for(int i = 1; i + (1<<j) - 1 <= n; i++){
            f[i][j] = max(f[i][j-1], f[i + (1<<(j-1))][j-1]);
        }
    }

    //处理询问
    while(m--){
        int l, r;
        scanf("%d%d", &l, &r);
        int k = log2(r - l + 1);
        printf("%lld\n", max(f[l][k], f[r - (1<<k) + 1][k])); //保证两个区间重叠
        
    }
    


    return 0;
}