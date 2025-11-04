include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100005;
int n,m;
int a[150], b[150];
int C[150], D[210];

void solve(){
    for(int i = 1; i <= n; i++){
        cin >> a[i] >> b[i];
    }

    memset(C, 0, sizeof(C));
    memset(D, 0, sizeof(D));
    
    for(int i = a[1]; i <= b[1]; i++) C[i] = 1;

    for(int i = 2; i <= n; i++){
        for(int j = 0; j <= m; j++){
            for(int k = a[i]; k <= b[i]; k++){
                D[j+k] += C[j];
            }
        }
        for(int j = 0; j <= m; j++){
            C[j] = D[j];
            D[j] = 0;
        }
    }
    cout << C[m] << endl;
    // Êä³ö´ð°¸
}

int main(){

    while(~scanf("%d%d", &n, &m)){
        solve();
    }
    return 0;
}