#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const int inf = 0x3f;
const int N = 200010;
#define lc p<<1
#define rc p<<1|1
ll n,w;
int a[N];
bool space;

/* struct node
{
    ll l,r,sum;
}tr[N*4]; */

inline ll read_long()
{
	space=0;
	register ll s=0,w=1;
	register char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')w=-1;c=getchar();}
	while(c>='0'&&c<='9')s=(s<<1)+(s<<3)+c-48,c=getchar();
	if(c==' ')  space=1;
	return s*w;
}

inline int read_int()
{
	space=0;
	register int s=0,w=1;
	register char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')w=-1;c=getchar();}
	while(c>='0'&&c<='9')s=(s<<1)+(s<<3)+c-48,c=getchar();
	if(c==' ')  space=1;
	return s*w;
}


struct node
{
    ll l,r,sum,add,minn;
}tr[N*4];

//传递懒标记
void pushdown(ll p){
    if(tr[p].add == 0) return;
    
    tr[lc].add += tr[p].add;
    tr[rc].add += tr[p].add;
    tr[lc].sum += tr[p].add*(tr[lc].r-tr[lc].l+1);
    tr[rc].sum += tr[p].add*(tr[rc].r-tr[rc].l+1);
    tr[lc].minn += tr[p].add;
    tr[rc].minn += tr[p].add;
    tr[p].add = 0;
}

void pushup(ll p){
    tr[p].sum = tr[lc].sum+tr[rc].sum;
    tr[p].minn = min(tr[lc].minn,tr[rc].minn);
}

//参数的l,r是区间端点
void build(ll p,ll l,ll r){
    tr[p] = {l,r,a[l],0,a[l]};
    if(l == r) return;
    //假如为[1,5],lc分配到了[1,3]，更大，所以算长度一半时大的要分给左子树
    ll m = (l+r)>>1;
    build(lc,l,m);
    build(rc,m+1,r);
    pushup(p);
}

//区间查询[x,y]
ll query(ll p,ll x,ll y){
    //覆盖了就没有加多余的了
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].sum;
    pushdown(p);
    ll m = (tr[p].l+tr[p].r)>>1;
    ll sum = 0;
    if(x <= m) sum += query(lc,x,y);
    if(y > m) sum += query(rc,x,y);
    return sum;
}

ll query_min(ll p,ll x,ll y){
    if(x <= tr[p].l && tr[p].r <= y) return tr[p].minn;
    pushdown(p);
    ll m = (tr[p].l+tr[p].r)>>1;
    ll retmin = infl;
    if(x <= m) retmin = min(retmin,query_min(lc,x,y));
    if(y > m) retmin = min(retmin,query_min(rc,x,y));
    return retmin;
}



void update(ll p,ll x,ll y,ll w){
    if(x <= tr[p].l && tr[p].r <= y){
        tr[p].add += w;
        tr[p].minn += w;
        tr[p].sum += (tr[p].r-tr[p].l+1)*w;
        return;
    }
    pushdown(p);
    ll m = (tr[p].l+tr[p].r)>>1;
    if(x <= m) update(lc,x,y,w);
    if(y > m) update(rc,x,y,w);
    pushup(p); //更新懒标记之前的节点
}


int main(){
    cin >> n;
    for(int i = 1; i <= n;i++){
        cin >> a[i];
    }
    cin >> w;
    build(1,1,n);
    while(w--){
        ll x = read_long(), y = read_long();  
        x++, y++;  

        //环形查询：一段区间分成两段区间就好了，最小值取两者最小
        if(space){
            ll v = read_long();
            if(x <= y) update(1,x,y,v);
            else{
                update(1,x,n,v);
                update(1,1,y,v);
            }
            
        }
        else{     
            ll ans;
            if(x <= y) ans = query_min(1,x,y); 
            else{
                ans = min(query_min(1,x,n),query_min(1,1,y));
            }
            cout << ans << endl;
        }
        
    }
    return 0;
}