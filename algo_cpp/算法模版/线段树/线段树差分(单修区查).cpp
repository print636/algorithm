#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int N = 100005;
#define lc p<<1
#define rc p<<1|1
ll n,m;
char s[N];
ll a[N];
ll b[N];

/* struct node
{
    ll l,r,sum;
}tr[N*4]; */


struct node
{
    ll l,r,sta,end; //没有懒标记
}tr[N*4];

//参数的l,r是区间端点
void build(ll p,ll l,ll r){
    tr[p] = {l,r,0,0};
    if(l == r) return;
    //假如为[1,5],lc分配到了[1,3]，更大，所以算长度一半时大的要分给左子树
    ll m = (l+r)>>1;
    build(lc,l,m);
    build(rc,m+1,r);
}

void update_sta(ll p,ll x,ll v){
    if(tr[p].l == x && tr[p].r == x){
        tr[p].sta += v;
        return;
    }
    ll m = (tr[p].l+tr[p].r)>>1;
    if(x <= m) update_sta(lc,x,v);
    else update_sta(rc,x,v);
    tr[p].sta = tr[lc].sta + tr[rc].sta;
}

void update_end(ll p,ll x,ll v){
    if(tr[p].l == x && tr[p].r == x){
        tr[p].end += v;
        return;
    }
    ll m = (tr[p].l+tr[p].r)>>1;
    if(x <= m) update_end(lc,x,v);
    else update_end(rc,x,v);
    tr[p].end = tr[lc].end + tr[rc].end;
}

//区间查询[x,y]
ll query_sta(ll p,ll x,ll y){
    //覆盖了就没有加多余的了
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].sta;
    ll m = (tr[p].l+tr[p].r)>>1;
    ll sum = 0;
    if(x <= m) sum += query_sta(lc,x,y);
    if(y > m) sum += query_sta(rc,x,y);
    return sum;
}

ll query_end(ll p,ll x,ll y){
    //覆盖了就没有加多余的了
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].end;
    ll m = (tr[p].l+tr[p].r)>>1;
    ll sum = 0;
    if(x <= m) sum += query_end(lc,x,y);
    if(y > m) sum += query_end(rc,x,y);
    return sum;
}


int main(){
    cin >> n >> m;
    build(1,1,n);

    while(m--){
        int op;
        cin >> op;
        if(op == 1){
            ll l,r;
            cin >> l >> r;
            update_sta(1,l,1);
            update_end(1,r,1);
        }
        else{
            ll l,r;
            cin >> l >> r;
            cout << query_sta(1,1,r) - query_end(1,1,l-1) << endl;              
       }
    }
    
    return 0;
}