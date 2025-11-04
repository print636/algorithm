#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f;
const int N = 101;
int n,m;
int D[N][N];
int L[N][N];

int slove(int day){
    int tmp[101][101];

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            tmp[i][j] = D[i][j];        
        }
    }

    for(int i = 0; i < n; i++){
        int val = day / n + (day % n >= i+1 ? 1 : 0);
        for(int j = 0; j < n; j++){
            tmp[i][j] = max(tmp[i][j]-val, L[i][j]);
            tmp[j][i] = max(tmp[j][i]-val, L[j][i]);
        }
    }

    for(int k = 0; k < n; k++){
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                if(tmp[i][j] > tmp[i][k] + tmp[k][j]){
                    tmp[i][j] = tmp[i][k] + tmp[k][j];
                }
            }
        }
    }

    int res = 0;
    for(int i = 0; i < n; i++){
        for(int k = 0; k < n; k++){
            res += tmp[i][k];
        }
    }
    return res;
}

int main(){

    cin >> n >> m;

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> D[i][j];        
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> L[i][j];
        }
    }

    int left = 0, right = 100000*n, ans = -1;
    while(left <= right){
        int mid = (left + right) / 2;

        if(slove(mid) <= m){
            right = mid - 1;
            ans = mid;
        }
        else{
            left = mid + 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}