#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f;
const int N = 200005;
//动态，不像下标一样僵硬
#define lc(x) tr[x].ch[0]
#define rc(x) tr[x].ch[1]

int n,m,a[N];
vector<int> v;

//给定序列a,求指定区间的第k小的值
//普通线段树的线段是下标区间，信息为区间最值或区间和
//权值线段树的线段是值域，信息为值域内有多少个数

//动态节点
struct node{
    int ch[2];
    int s;
}tr[N*22];

int root[N], idx; //root是根节点的多个版本，用于访问历史节点

//通过x给空间lc(x),rc(x)赋值
//build(root[0],1,n)
//一开始信息都是0
void build(int &x, int l, int r)
{
    x = ++idx;    //x即为tr数组下标（编号）
    if(l == r) return;
    int m = (l + r) >> 1;
    build(lc(x), l, m);
    build(rc(x), m + 1, r);
}

//x为前一版本，y为当前版本
//得到上一版本root[i-1],在传入当前版本root[i]
//for(int i = 1; i <= n; i++) insert(root[i-1],root[i],1,n,a[i]);

void insert(int x, int &y, int l, int r, int v){
    y = ++idx;
    tr[y] = tr[x];
    tr[y].s++;
    if(l == r) return;
    int m = (l + r) >> 1;
    //如果数是小的那么传入上一版本的左和新建的左，且因为新建的左要继续往下走，所以第二个参数是引用
    if(v <= m) insert(lc(x), lc(y), l, m, v);
    //否则传入上一版本的右和新建的右
    else insert(rc(x), rc(y), m + 1, r, v);
}

//查询第区间[1,r]第k小（二分）
//[l,r] = [1,r] - [1,l-1]
//x为前一版本,y为当前版本
//query(root[l-1], root[r], 1, n, k);

int query(int x, int y, int l, int r, int k){
    if(l == r) return l;
    int m = (l + r) >> 1;
    int s = tr[lc(y)].s - tr[lc(x)].s;  //就是从x开始，到y，插入了多少个这个范围的数
    //如果插入的这个范围的数的个数小于k，就说明第k小的数在左边
    if(k <= s) return query(lc(x), lc(y), l, m, k);
    //大于说明在右子树（更大）,传入的k要剪掉小的s个，比如第4小，而左边（小的数）只多了3个，说明我们要找右边的第一小
    else return query(rc(x), rc(y), m + 1, r, k - s);
}


//离散化(大值域->小值域)
//三部曲：排序，去重，二分找下标

int getid(int x){
    return lower_bound(v.begin(), v.end(), x) - v.begin() + 1;  //返回的是下标
}

int main(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        scanf("%d", &a[i]);
        v.push_back(a[i]);
    }
    //离散化
    //排序
    sort(v.begin(), v.end());
    //去重
    v.erase(unique(v.begin(), v.end()), v.end()); //把重复的数据放到后面并删除
    int vn = v.size();
    for(int i = 1; i <= n; i++){
        insert(root[i-1], root[i], 1, vn, getid(a[i]));
        //root[i-1]是前一版本，root[i]是当前版本，1,n是区间，getid(a[i])是当前版本的第i个数的离散化下标
    }
    for(int i = 1; i <= m; i++){
        int l,r,k;
        cin >> l >> r >> k;
        cout << v[query(root[l-1], root[r], 1, vn, k) - 1] << endl;
    }

    return 0;
}