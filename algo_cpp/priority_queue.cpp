#include<iostream>
#include<queue>
using namespace std;

int main()
{
    int arr[] = {6,4,3,5,2,1};

    priority_queue<int> pq(arr,arr+6);

    pq.push(10);
    pq.push(8);
    pq.push(11);

    cout << pq.top() << endl;
    pq.pop();
    pq.pop();
    pq.pop();
    cout << pq.top() << endl;
    cout << pq.size() << endl;

    return 0;

}