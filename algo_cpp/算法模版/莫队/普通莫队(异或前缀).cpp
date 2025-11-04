#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int N = 100005;
ll n,m,k;
ll a[N];
ll pre[N];
ll res;
ll ans[N];
int pos[N];
int cnt[2000005];

struct Q{
    int l,r,k;
}q[N];

//区间的所有满足条件子区间：前缀数组范围中满足条件的一对元素

//此题答案个数的计算方式参考leetcode两数之和

void add(int x){
    res += cnt[pre[x] ^ k];
    cnt[pre[x]]++;
}

void del(int x){
    cnt[pre[x]]--;
    res -= cnt[pre[x] ^ k];
}


int main(){
    cin >> n >> m >> k;
    //分块
    int siz = sqrt(n);
    for(int i = 1;i <= n;i++){
        cin >> a[i];
        pre[i] = pre[i-1] ^ a[i];
        pos[i] = i/siz;
    }
    //离线处理
    for(int i = 0; i < m; i++){
        cin >> q[i].l >> q[i].r;
        q[i].l--;  //这里为什么l要往左加一个呢，因为前缀和是从一个'0'开始的
                   //表示[1,i]时就pre[i] - pre[0], 没这个'0'的话就没法表示
        q[i].k = i;
    }

    sort(q,q+m,[](Q a,Q b){
        return pos[a.l] == pos[b.l] ? a.r < b.r : pos[a.l] < pos[b.l];
    });

    //开始应该没有元素
    int l = 1,r = 0;
    for(int i = 0; i < m; i++){
        while(q[i].l < l) add(--l);
        while(q[i].r > r) add(++r);
        while(q[i].l > l) del(l++);
        while(q[i].r < r) del(r--);
        ans[q[i].k] = res;
    }

    for(int i = 0; i < m; i++){
        cout << ans[i] << endl;
    }

    return 0;
}

