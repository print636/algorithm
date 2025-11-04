class Solution {
public:
    string finalString(string s) {
        bool tail = true;
        deque<char> q;
        for(char c : s){
            if(c == 'i') tail = !tail;
            else if(tail) q.push_back(c);
            else q.push_front(c);
        }
        return tail? string(q.begin(), q.end()) : string(q.rbegin(), q.rend()); 
        
    }
};