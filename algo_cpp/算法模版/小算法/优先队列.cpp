#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define infl  0x3f3f3f3f3f3f3f3f
const ll inf = 0x3f;
const ll N = 20005;
ll n,m;
ll a[N];
ll T;
//大意：达到某个值后，退出，由另一个补上来

//判断此时的T行不行
bool f(ll t){
    ll y = 0; //上一头牛什么时候结束的
    ll sumtime = 0;  //存时间和
    //小根堆，堆顶元素最小
    priority_queue<int, vector<int>, greater<int> > pq;

    for(int i = 1;i <= t;i++){
        pq.push(a[i]);
    }

    //用堆顶元素与下一个表演的交换并更新时间
    for(int i = t+1; i <= n; i++){
        sumtime += pq.top() - y;
        y = pq.top();
        pq.pop();
        pq.push(a[i] + y);
        if(sumtime > m){
            return false;
        }
    }
    ll ad = 0;
    while(!pq.empty()){
        ad = max(ad, pq.top() - y);
        pq.pop();
    }
    if(ad + sumtime > m){
        return false;
    }

	return true; 
}

int main(){
    cin >> n >> m;

    for(int i = 1;i <= n;i++){
        scanf("%lld", &a[i]);
    }

    ll l = 1;
    ll r = 10005;
    ll ans = 0;
    while(l <= r){
        ll mid = (l + r) >> 1;
        if(f(mid)){
            ans = mid;
            r = mid - 1;
        }
        else{
            l = mid + 1;
        }
    }
    cout << ans << endl;

    return 0;
}