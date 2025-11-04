#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 100005;
ll f[N][20];
ll a[N];
ll num[N];
ll n,m;

int main(){
    
    while(1){
        memset(f, 0, sizeof(f));
        memset(a, 0, sizeof(a));
        memset(num, 0, sizeof(num));
        cin >> n; 
        if(!n) break;
        cin >> m;
        for(int i = 1; i <= n; i++){
            cin >> num[i];
            if(i == 1){
                a[i] = 1;
                continue;
            }     
            if(num[i] == num[i-1]){
                a[i] = a[i-1] + 1;
            }
            else{
                a[i] = 1;
            }
        }

        for(int i = 1; i <= n; i++){
            f[i][0] = a[i];
        }
                
        //先枚举长度再枚举起点
        for(int j = 1; (1<<j) <= n; j++){
            for(int i = 1; i + (1<<j) - 1 <= n; i++){
                f[i][j] = max(f[i][j-1], f[i + (1<<(j-1))][j-1]);
            }
        }

        //处理询问
        while(m--){
            ll l, r;
            scanf("%lld%lld", &l, &r);
            
            //这里考虑切开来的
            ll t = l;
            while(t <= r && num[t] == num[t-1]) t++;
            ll k = log2(r - t + 1);
            ll tt;   
            if(t > r){
                tt = 0;
            }
            else{
                tt = max(f[t][k], f[r - (1<<k) + 1][k]);
            }
            printf("%lld\n", max(t-l, tt)); //保证两个区间重叠   
        }

    }
    return 0;
}