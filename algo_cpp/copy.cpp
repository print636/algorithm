#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1e6 + 10;
const ll p = 998244353;
int m[N];
int n;
ll a[N];

ll quickpow(ll a,ll b){
    ll ans = 1;
    while(b){
        if(b & 1) ans = ans * a % p;
        a = a * a % p;
        b >>= 1;
    }
    return ans;
}

ll inv(ll a, ll b){
    return quickpow(a,b-2);
}


int main(){

    cin >> n;
    for(int i = 1; i <= n; i++){
        scanf("%d", &m[i]);
    }
    
    a[0] = 1;
    a[1] = 1;
    for(ll i = 2; i <= 1000000; i++){
        a[i] = a[i-1] * (4*i - 2) % p * inv(i+1, p) % p;
    }

    for(int i = 1; i <= n; i++){
        printf("%lld\n", a[m[i]]);
    }
    
    return 0;
}