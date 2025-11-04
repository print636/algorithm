#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int N = 500005;
int n,m,t;
int maxx[N];
int minn[N];
int cnt[N];
int main(){

    cin >> n >> m >> t;
    memset(minn, inf, sizeof(minn));
    vector<vector<int>> v(n + 1, vector<int>(m + 1));
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            int tmp;
            scanf("%d", &tmp);
            v[i][j] = tmp;
        }
    }

    for(int i = 1; i <= m; i++){
        for(int j = 1; j <= n; j++){
            int u = v[j][i];
                        
        }
        
    }

    for(int i = 1; i <= t; i++){
        printf("%d %d\n", minn[i], maxx[i]);
    }
    return 0;
}

