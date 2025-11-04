#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf = 0x3f;
const int N = 500001;
#define lc p<<1
#define rc p<<1|1
ll n,m;
ll a[N];

/* struct node
{
    ll l,r,sum;
}tr[N*4]; */


struct node
{
    ll l,r,sum,add;
}tr[N*4];

void pushdown(ll p){
    if(tr[p].add == 0) return;
    
    tr[lc].sum += tr[p].add * (tr[lc].r-tr[lc].l+1);
    tr[rc].sum += tr[p].add * (tr[rc].r-tr[rc].l+1);
    tr[lc].add += tr[p].add;
    tr[rc].add += tr[p].add;
    tr[p].add = 0; //懒标记清零
}

void pushup(ll p){
    tr[p].sum = tr[lc].sum+tr[rc].sum;
}



//参数的l,r是区间端点
void build(ll p,ll l,ll r){
    tr[p] = {l,r,a[l],0};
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
    if(x <= m) sum += query(lc,x,y);
    if(y > m) sum += query(rc,x,y);
    return sum;
}



void updates(ll p,ll x,ll y, ll val){
    if(x <= tr[p].l && tr[p].r <= y){
        tr[p].sum += (tr[p].r-tr[p].l+1)*val;
        tr[p].add += val;
        return;
    }
    ll m = (tr[p].l+tr[p].r)>>1;
    pushdown(p);
    if(x <= m) updates(lc,x,y,val);
    if(y > m) updates(rc,x,y,val);
    pushup(p); //更新懒标记之前的节点
}



int main(){
    cin >> n >> m;
    for(ll i = 1;i <= n;i++) cin >> a[i];
    build(1,1,n);
    while(m--){
        ll op;
        cin >> op;
        if(op == 1){
            ll x,y,k;
            cin >> x >> y >> k;
            updates(1,x,y,k);
            
        }
        else if(op == 2){
            ll x;
            cin >> x;
            updates(1,1,1,x);
            
        }
        else if(op == 3){
            ll x;
            cin >> x;
            updates(1,1,1,-x);
            
        }
        else if(op == 4){
            ll x,y;
            cin >> x >> y;
            cout << query(1,x,y) << endl;
            
        }
        else{
            cout << query(1,1,1) << endl;
        }
    }


    return 0;
}