#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf = 0x3f;
const int N = 100005;
#define lc p<<1
#define rc p<<1|1
ll n,m,mod;
ll a[N];

/* struct node
{
    ll l,r,sum;
}tr[N*4]; */


struct node
{
    ll l,r,sum,add,mul;
}tr[N*4];

void calc(node &t,ll v, ll m){
    t.sum = (t.sum * m + (t.r-t.l+1) * v) % mod;
    t.mul = (t.mul * m) % mod;
    t.add = (t.add * m + v) % mod;
}

void pushdown(ll p){ 
    calc(tr[lc],tr[p].add,tr[p].mul);
    calc(tr[rc],tr[p].add,tr[p].mul);
    tr[p].add = 0; //懒标记清零
    tr[p].mul = 1;
}

void pushup(ll p){
    tr[p].sum = (tr[lc].sum + tr[rc].sum) % mod;
}

//参数的l,r是区间端点
void build(ll p,ll l,ll r){
    tr[p] = {l,r,a[l],0,1};
    if(l == r) return;
    ll m = (l+r)>>1;
    build(lc,l,m);
    build(rc,m+1,r);
    pushup(p);
}



//区间查询[x,y]
ll query(ll p,ll x,ll y){
    //覆盖了就没有加多余的了
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].sum;

    ll m = (tr[p].l+tr[p].r)>>1;
    pushdown(p);
    ll sum = 0;
    if(x <= m) sum = (query(lc,x,y) + sum) % mod;
    if(y > m) sum = (query(rc,x,y) + sum) % mod;
    return sum;
}


void updates(ll p,ll x,ll y, ll v, ll m){
    if(x > tr[p].r || y < tr[p].l) return;
    if(x <= tr[p].l && tr[p].r <= y){
        calc(tr[p],v,m);
        return;
    }
    pushdown(p);
    updates(lc,x,y,v,m);
    updates(rc,x,y,v,m);
    pushup(p); //更新懒标记之前的节点
}



int main(){
    cin >> n >> mod;   
    for(int i = 1;i <= n;i++){
        cin >> a[i];
    }
    build(1,1,n);
    cin >> m;
    while(m--){
        int op;
        cin >> op;
        if(op == 1){
            ll x,y,k;
            cin >> x >> y >> k;
            updates(1,x,y,0,k);
        }
        else if(op == 2){
            ll x,y,k;
            cin >> x >> y >> k;
            updates(1,x,y,k,1);
        }
        else{
            int x,y;
            cin >> x >> y;
            cout << query(1,x,y) << endl;
        }
    }
    
    return 0;
}