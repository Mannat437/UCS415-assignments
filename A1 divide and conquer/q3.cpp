//Implement Quick Sort for arr[n] = { 4, 2, 6, 9, 2 }

#include<bits/stdc++.h>
using namespace std;
int partition(vector<int>& arr,int p, int r){
    int x=arr[r];
    int i=p-1;
    for (int j=p;j<r;j++){
        if (arr[j]<x){
            i++;
            swap(arr[i],arr[j]);
        }
    }
    swap(arr[i+1],arr[r]);
    return i+1;
}
void quick_sort(vector<int>& arr,int p,int r){
    if (p<r){
        int q=partition(arr,p,r);
        quick_sort(arr,p,q-1);
        quick_sort(arr,q+1,r);
    }
}
int main(){
    vector<int> arr={4,2,6,9,2};
    int n=arr.size();
    quick_sort(arr,0,n-1);
    cout<<"sorted array is "<<endl;
    for (int i=0;i<n;i++){
        cout<<arr[i]<<" ";
    }
    return 0;
}