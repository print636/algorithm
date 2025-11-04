#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 200005;
ll n,k;
ll a[N]; 
//下标为a数组中的数值
ll tr1[1000005]; //左边更大的
ll tr2[1000005]; //右边更小的

//题意：求去掉某个区间后剩下数组中逆序对的个数
ll lowbit(ll x){
    return x & (-x);
}

void update(ll* tr,ll x,ll v){
    while(x <= 1e6){
        tr[x] += v;
        x += lowbit(x);
    }
}

//下标为x的前缀和
ll query(ll* tr,ll x){
    ll sum = 0;
    while(x){
        sum += tr[x];
        x -= lowbit(x);
    }
    return sum;
}

void solve(){
    cin >> n >> k;
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }
    ll sum = 0;
    //先求出一开始有多少个
    for(int i = n; i > 0; i--){
        //大于等于a[i]的下标会加一
        update(tr2, a[i], 1);  
        //查询下标为a[i]-1的前缀和
        sum += query(tr2, a[i] - 1);
    }
    ll ans = (sum >= k);

    //双指针降低复杂度，如果大的区间满足则其包含的小的区间也可以
    ll l = 1, r = 1;
    while(r <= n){
        //删掉a[r]的贡献
        update(tr2, a[r], -1);
        sum -= query(tr2, a[r] - 1); //a[r]后面小于a[r]的数的个数
        sum -= query(tr1, 1e6) - query(tr1, a[r]); //a[r]前面大于a[r]的数的个数

        //注意tr1并没有预处理，而在删掉l的时候更新，因为l始终小于等于r,a[r]前面大于a[r]的数可以统计出来
        //不停的加上a[l]元素直到满足条件
        while(l <= r && sum < k){
            update(tr1, a[l], 1);
            sum += query(tr2, a[l] - 1);
            sum += query(tr1, 1e6) - query(tr1, a[l]);
            l++;
        }

        ans += (r - l + 1);
        r++;
    }

    cout << ans << endl;
    
}

int main(){
    solve();    
    return 0;
}