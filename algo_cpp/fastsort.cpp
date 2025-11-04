#include<iostream>

using namespace std;

void QuickSort(int arr[],int low,int high)
{
    int i = low;
    int j = high;

    if(i < j)
    {
        int temp = arr[i];
        while(i < j)
        {
            while(i < j && arr[j] >= temp)
            {
                j--;
            }
            if(i < j){
                arr[i] = arr[j];
                i++;
            }

            while(i < j && arr[i] <= temp){
                i++;
            }
            if(i < j){
                arr[j] = arr[i];
                j--;
        
            }
            
        }
        arr[i] = temp;
        QuickSort(arr,low,i-1);
        QuickSort(arr,i+1,high);
    }

    
}



int main()
{
    int arr[] = {4,2,8,9,5,7,1,3};
    QuickSort(arr,0,7);

    for(int i=0;i<8;i++)
    {
        cout<<arr[i]<<" ";
    }
    system("pause");
    return 0;
}