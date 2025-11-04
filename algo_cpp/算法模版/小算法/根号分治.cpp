#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int N = 150005;
int m,n;
int a[N];
int f[410][410];

int main(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }
    for(int p = 1; p <= 400; p++){
        for(int i = 1; i <= n; i++){
            f[p][i%p] += a[i];
        }
    }

    while(m--){
        char opt;
        cin >> opt;
        if(opt == 'C'){
            int x,y;
            cin >> x >> y;
            for(int p = 1; p <= 400; p++){
                f[p][x%p] += y - a[x]; 
            }
            a[x] = y;
        }
        else{
            int x,y;
            cin >> x >> y;
            if(x <= 400){
                cout << f[x][y] << endl;
            }
            else{
                int ans = 0;
                for(int i = y; i <= n; i += x){
                    ans += a[i];
                }
                cout << ans << endl;
            }

        }

    }
    return 0;
}
