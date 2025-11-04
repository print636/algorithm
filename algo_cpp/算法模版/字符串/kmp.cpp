#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
const int N = 100005;

int kmp(string p, string s){
    vector<int> next;
    next.push_back(0);
    for(int i = 1, j = 0; i < (int)p.length(); i++){
        while(j > 0 && p[i] != p[j]){
            j = next[j - 1];
        }
        if(p[i] == p[j]){
            j++;
        }
        next.push_back(j);
    }

    for(int i = 0, j = 0; i < (int)s.length(); i++){
        while(j > 0 && s[i] != p[j]){
            j = next[j - 1];
        }
        if(s[i] == p[j]){
            j++;
        }
        if(j == (int)p.length()){
            //cout << "Found pattern at index " << i - j << endl;
            //j = next[j - 1];
            return 1;
        }
    }
    return 0;
}
int main(){
    string p,s;
    cin >> p >> s;
    cout << kmp(p,s) << endl;
}