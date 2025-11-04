// ±º‰∏¥‘”∂»£∫n3
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100005;
int n,m;
int a[11];
double fac[11];
double C[11], D[22];

void init(){
    fac[0] = fac[1] = 1;
    for(int i = 2; i <= 10; i++){
        fac[i] = fac[i-1] * i;
    }
}

double solve(){
    for(int i = 1; i <= n; i++){
        scanf("%d", &a[i]);
    }
    for(int i = 0; i <= m; i++){
        C[i] = 0;
        D[i] = 0;
    }
    for(int i = 0; i <= a[1]; i++) C[i] = 1.0/fac[i];
    for(int i = 2; i <= n; i++){
        for(int j = 0; j <= m; j++){
            for(int k = 0; k <= a[i]; k++){
                D[j+k] += C[j]/fac[k];
            }
        }
        for(int j = 0; j <= m; j++){
            C[j] = D[j];
            D[j] = 0;
        }
    }
    return C[m]*fac[m];
}

int main(){
    init();
    while(~scanf("%d%d", &n, &m)){
        printf("%.0lf\n", solve());
    }
    
    return 0;
}