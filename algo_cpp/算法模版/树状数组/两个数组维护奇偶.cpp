#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 200010;
int n,m;
int a[N];
int ta[N];
int tb[N];


void changeta(int x, int y){
    while(x <= n) ta[x] ^= y, x += x & -x;
}

void changetb(int x, int y){
    while(x <= n) tb[x] ^= y, x += x & -x;
}

//查询函数都没写QWQ
int queryta(int x){
    int ans = 0;
    while(x){
        ans ^= ta[x];
        x -= x & -x;
    }
    return ans;
}

int querytb(int x){
    int ans = 0;
    while(x){
        ans ^= tb[x];
        x -= x & -x;
    }
    return ans;
}

int main(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        cin >> a[i];
        //第一次赋值不用异或原数，因为初始为0
        //奇数
        if(i & 1){
            changeta((i+1)/2, a[i]);
        }
        //偶数
        else{
            changetb(i/2, a[i]);
        }
    }

    for(int i = 1; i <= m; i++){
        int op;
        cin >> op;
        if(op == 1){
            int x, y;
            cin >> x >> y;
            if(x & 1){
                changeta((x+1)/2, a[x]^y);
            }
            else{
                changetb(x/2, a[x]^y);
            }
            a[x] = y; //记得更新
        }
        else{
            int l,r;
            cin >> l >> r;
            if((l & 1) != (r & 1)) printf("0\n");
            else{
                if(r & 1){
                    printf("%d\n", queryta((r+1)/2) ^ queryta((l-1)/2));
                }
                else{
                    printf("%d\n", querytb(r/2) ^ querytb(l/2-1));
                }
            }
        }
    }

    return 0;
}