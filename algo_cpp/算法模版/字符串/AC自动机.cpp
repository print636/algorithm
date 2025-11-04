#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 100005;
int n,m;
int a[N];
int la[N]; //自动机：下标为i,数字a[i]的上一个相同值的位置（有点绕）

//题意：一个字符串区间中是否存在啊a[i-1] = a[i+1];

void solve(){
    cin >> n >> m;
    map<int, int> mp; //记录数字当前的位置
    for(int i = 1; i <= n; i++){
        cin >> a[i];
        if(mp.count(a[i])){
            la[i] = mp[a[i]]; //如果记过该数字，则更新上一次出现的位置
        }
        mp[a[i]] = i; 
    }
    for(int i = n; i >= 0; i--){
        //如果上一个相同的是相邻的，则要得到上两次出现的位置（因为从前第2个位置开始）
        if(la[i] == i-1){
            la[i] = la[la[i]]; 
        }
    }
    //接下来我们要la[l,r]中的最大值，该最大值大于等于l,则存在
    //可以用线段树，但此题可以不用(还是不能暴力，因为有多次询问)
    
    for(int i = 1; i <= n; i++){
        la[i] = max(la[i], la[i-1]);  //为何可以这样预处理呢，因为la[l]取的最大值一定小于l,不会对结果有影响
    } 
    //那假如la[l]如果能取到la[l-1]且大于l就不行了,区间外会影响区间内

    while(m--){
        int l,r;
        cin >> l >> r;
        if(la[r] >= l){
            cout << "YES" << endl;
        }
        else{
            cout << "NO" << endl;
        }
    }
}

int main(){

    solve();    
    
    return 0;
}