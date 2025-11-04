#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 100005;
int n,k;
//建立小根堆
priority_queue<ll, vector<ll> , greater<ll> > q;

struct node{
    ll x,y;
} s[N];

bool cmp1(node a, node b){
    return a.x < b.x;
}

bool cmp2(node a, node b){
    return a.y < b.y;
}

ll lc[N], rc[N];
ll L[N], R[N];
ll D[N], U[N];

//维护每个矩形的大小（包含了被分配的所有点）
void maintain(int x){
    L[x] = R[x] = s[x].x;
    D[x] = U[x] = s[x].y;

    if(lc[x]){
        L[x] = min(L[x], L[lc[x]]);
        R[x] = max(R[x], R[lc[x]]);
        D[x] = min(D[x], D[lc[x]]);
        U[x] = max(U[x], U[lc[x]]);
    }
    if(rc[x]){
        L[x] = min(L[x], L[rc[x]]);
        R[x] = max(R[x], R[rc[x]]);
        D[x] = min(D[x], D[rc[x]]);
        U[x] = max(U[x], U[rc[x]]);
    }
}



int build(int l, int r){
    if(l > r) return 0;
    int mid = (l + r) >> 1;


    //计算两个维度的（方差？）分散度
    //选一个分散的作为分割的维度
    double av1 = 0, av2 = 0;
    double va1 = 0, va2 = 0;
    for(int i = l; i <= r ; i++){
        av1 += s[i].x;
        av2 += s[i].y;
    }
    av1 /= (r - l + 1);
    av2 /= (r - l + 1);

    for(int i = l; i <= r; i++){
        va1 += (s[i].x - av1) * (s[i].x - av1);
        va2 += (s[i].y - av2) * (s[i].y - av2);
    }

    //O(n)时间把中位数放到mid中,如一区间(1,n)，则它储存的点下标mid放了真的值mid（分割点）
    if(va1 > va2){
        //找到x坐标的中位数
        nth_element(s + l, s + mid , s + r + 1, cmp1);
    }
    else{
        //找到y坐标的中位数
        nth_element(s + l, s + mid , s + r + 1, cmp2);
    }
    //返回时记录每个节点的左右儿子
    lc[mid] = build(l, mid - 1);
    rc[mid] = build(mid + 1, r);
    //维护矩形大小
    maintain(mid);
    return mid;
}

ll sq(ll x){
    return x * x;
}

//判断点与一个矩形的最远距离
ll getdis(ll a, ll b){
    return max(sq(s[a].x - L[b]), sq(s[a].x - R[b])) +
           max(sq(s[a].y - D[b]), sq(s[a].y - U[b]));
}

void query(int l, int r, int x){
    //询问的范围有3个
    //1.询问点x与分割点mid的距离
    //2.询问点x与左儿子的矩形
    //3.询问点x与右儿子的矩形
    if(l > r){
        return;
    }
    int mid = (l + r) >> 1;
    long long  t = sq(s[mid].x - s[x].x) + sq(s[mid].y - s[x].y);

    //先问一下分割点
    if(t > q.top()) q.pop(), q.push(t);

    ll disl = getdis(x, lc[mid]), disr = getdis(x, rc[mid]);

    //两个矩形都满足
    if(disl > q.top() && disr > q.top()){
        //先询问价值更大的矩形（更远的）
        if(disl > disr){
            query(l, mid - 1, x);
            //左边全问完了发现右边有可能还有,则问右边
            if(disr > q.top()){
                query(mid + 1, r, x);
            }
        }
        else{
            query(mid + 1, r, x);
            if(disl > q.top()){
                query(l, mid - 1, x);
            }
        }
    }

    else{
        //反过来想如果disl <= q.top(),是不是就不用问了，因为没有影响了
        if(disl > q.top()) query(l ,mid - 1, x);
        if(disr > q.top()) query(mid + 1, r, x);
    }
}


int main(){
    cin >> n >> k;
    //无序对k*2
    k *= 2;

    //维护一个大小为2k的小堆，堆顶即为第2k小元素
    for(int i = 1; i <= k; i++){
        q.push(0);
    }

    for(int i = 1; i <= n; i++){
        cin >> s[i].x >> s[i].y;
    }

    build(1,n);

    //枚举每个点
    for(int i = 1; i <= n; i++) query(1, n, i);

    cout << q.top() << endl;

    return 0;

}

