#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 500005;
int n,m,s[N];

struct node{
    int val,pos;
}a[N];

void change(int x, int k){
    while(x <= n) s[x] += k,x += x & -x;
}

int query(int x){
    int ret = 0;
    while(x) ret += s[x],x -= x & -x;
    return ret;
}


int main(){
    cin >> n;
    for(int i = 1; i <= n; i++){
        scanf("%d", &a[i].val),a[i].pos = i;
    }

    //降序排列,为什么相同时pos大的在前呢，因为若pos小的在前，那么遍历到pos大的时候就会加上1，多出了相同这一种情况，而实际上不用
    sort(a + 1, a + n + 1, [](node x, node y){
            if(x.val == y.val) return x.pos > y.pos;
            else return x.val > y.val;
        });

    ll ans= 0;
    for(int i = 1; i <= n; i++){
        ans += query(a[i].pos - 1);
        change(a[i].pos, 1);
    }
    printf("%lld",ans);

    return 0;
}