#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 5e4 + 10;
int n,m;
struct BIT{
    ll c[N];

    void add(int x,int v){
        for(int i = x; i <= n; i += i & -i) c[i] += v;
    }

    ll query(int x){
        ll res = 0;
        for(int i = x; i; i -= i & -i) res += c[i];
        return res;
    }
}a,b;
//a : di区间和
//b : di * (i-1)区间和




struct Q{
    int opt,x,y,id;
    ll k;
}q[N],q1[N],q2[N];
int cnt;
int ans[N];

//solve参数解释：
//l,r : 操作区间
//L,R : 值域区间
//树状数组维护的啥呢：树状数组不是可以维护区间和吗，这里维护的是
//每个区间的（注意这里其实是值域）大于mid的数的个数
void solve(int l, int r, int L, int R){
    if(l > r) return;

    if(L == R){
        for(int i = l; i <= r; i++) ans[q[i].id] = L;
        return;
    }

    int mid = (L + R) >> 1;
    //分流
    int p1 = 0, p2 = 0;

    //枚举操作
    for(int i = l; i <= r; i++){
        int x = q[i].x, y = q[i].y;
        if(q[i].opt == 1){
            if(q[i].k > mid){
                a.add(x,1),a.add(y+1,-1);
                b.add(x,x-1),b.add(y+1,-y);
                q2[++p2] = q[i];
            }
            else{
                q1[++p1] = q[i];
            }
        }
        else{
            ll s = a.query(y) * y - b.query(y) - (a.query(x-1) * (x-1) - b.query(x-1));
            if(s >= q[i].k){
                q2[++p2] = q[i];
            }
            else{
                q[i].k -= s;
                q1[++p1] = q[i];
            }
        }
    }

    //清空贡献
    for(int i = 1; i <= p2; i++){
        if(q2[i].opt == 1){
            int x=q2[i].x,y=q2[i].y;
            a.add(x,-1),a.add(y+1,1),
            b.add(x,-x+1),b.add(y+1,y);
        }
    }

    for(int i = 1; i <= p1; i++) q[l+i-1] = q1[i];
    for(int i = 1; i <= p2; i++) q[l+p1+i-1] = q2[i];

    solve(l,l+p1-1,L,mid);
    solve(l+p1,r,mid+1,R);
}

int main(){
    scanf("%d%d", &n, & m);

    for(int i = 1; i <= m; i++){
        scanf("%d%d%d%lld", &q[i].opt, &q[i].x, &q[i].y, &q[i].k);
        if(q[i].opt == 2){
            q[i].id = ++cnt;
        }
    }

    solve(1,m,-n,n);
    for(int i = 1; i <= cnt; i++){
        printf("%d\n", ans[i]);
    }
}