#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
typedef long long ll;
#define MAXN 10
ll f[MAXN][10];



ll dfs(int pos, int pre, bool flag, int *a){
    if(pos == 0){
        return 1;
    }
    
    ll ret = f[pos][pre];
    if(flag && ret != -1){
        return ret;
    }
    ret = 0;
    
    int maxn = flag ? 9 : a[pos];
    
    for(int i = 0; i <= maxn; i++){
        if(i == 4 || (i == 2 && pre == 6))
        {}
        else{
            ret += dfs(pos - 1, i, flag || i < maxn, a);
        }  
    }
    if(flag) {
        f[pos][pre] = ret;
    }

    return ret;

}


ll g(ll x){
    memset(f, -1, sizeof(f));
    if(x == 0){
        return 1;
    }
    
    int n = 0;
    int a[MAXN];
    while(x){
        a[++n] = x % 10;
        x /= 10;
    }

    return dfs(n, 0, false, a);
}


int main()
{
    
    
    while(true){
        ll a, b;
        scanf("%lld%lld", &a, &b);
        if(a == 0 && b == 0){
            break;
        }
        printf("%lld\n", g(b) - g(a-1));
    }      
  
    return 0;

}