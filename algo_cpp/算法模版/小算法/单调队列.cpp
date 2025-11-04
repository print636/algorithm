#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 2000005;
ll a[N];
ll q[N];
ll n,m;


int main(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        scanf("%lld", &a[i]); 
    }
    int head = 1;
    int tail = 0;
    printf("0\n");
    //当遍历到i点时打印的其实是i+1点的信息
    for(int i = 1; i < n; i++){
        while((head <= tail) && (i - q[head]) >= m) head++;
        //保证队列中元素是递增的（head->tail），又控制了长度为m,这样head即为该数前m个数的最小值
        while((head <= tail) && a[q[tail]] >= a[i]) tail--;
        tail++;
        q[tail] = i;
        printf("%lld\n", a[q[head]]);
    }
    return 0;
    
}
