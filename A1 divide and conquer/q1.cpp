//Consider an array arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91} and use Binary Search to find the target 23.

#include<bits/stdc++.h>
using namespace std;
int binary_search(vector<int> &arr,int low,int high,int key){
    if(low<=high){
        int mid=low+(high-low)/2;
        if (arr[mid]==key) return mid;
        else if (arr[mid]>key) return binary_search(arr,low,mid-1,key);
        else return binary_search(arr,mid+1,high,key);
    }
    return -1;
}
int main(){
    vector<int> arr={2,5,8,12,16,23,38,56,72,91};
    int n=arr.size();
    int index=binary_search(arr,0,n-1,23);
    if(index==-1){
        cout<<23<<" not found in the array"<<endl;
    }
    else{
        cout<<23<<" found at index "<<index<<endl;
    }

    return 0;
}