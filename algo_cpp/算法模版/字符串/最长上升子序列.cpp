#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1005;
int n,m,k,x,y,z;
int ans;
int a[N];
int b[N];
int len;

//查找第一个大于等于的元素，替换该元素
int find(int x){
    int l = 1;
    int r = len; 
    int mid;
    while(l <= r){
        mid = (l + r) >> 1;
        if(x > b[mid]){
            l = mid + 1;
        }
        else{
            r = mid - 1;
        }
    }
    return l;
}

int main(){
    cin >> n;
    len = 1;

    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }

    b[1] = a[1];
    int j;
    for(int i = 2; i <= n; i++){
        //大于则添加
        if(a[i] > b[len]){
            b[++len] = a[i];
        }
        else{ //小于等于则替换
            j = find(a[i]); //如果加入的数小了那么要找到b[]中适合的位置插入，再从该位置开始查找
            b[j] = a[i];
        }
    }
    cout << len << endl;
    return 0;
}