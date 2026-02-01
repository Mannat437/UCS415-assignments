//Implement Merge sort for the given array int arr[] = {12, 11, 13, 5, 6, 7}. After implementing Merge Sort, apply the same implementation to sort another array: int arr2[] = {38, 27, 43, 3, 9, 82, 10}.

#include<bits/stdc++.h>
using namespace std;
void merge(vector<int>& arr,int low, int mid, int high){
    int n1=mid-low+1;
    int n2=high-mid;
    vector<int> l(n1),r(n2);
    for (int i=0;i<n1;i++){
        l[i]=arr[low+i];
    }
    for (int i=0;i<n2;i++){
        r[i]=arr[mid+1+i];
    }
    int i=0,j=0,k=low;
    while(i<n1 && j<n2){
        if (l[i]<=r[j]){
            arr[k++]=l[i++];
        }
        else{
            arr[k++]=r[j++];
        }
    }
    while(i<n1){
        arr[k++]=l[i++];
    }
    while(j<n2){
        arr[k++]=r[j++];
    }
}
void merge_sort(vector<int>& arr,int low, int high){
    if (low<high){
        int mid=low+(high-low)/2;
        merge_sort(arr,low,mid);
        merge_sort(arr,mid+1,high);
        merge(arr,low,mid,high);
    }
}
int main(){
    vector<int> a1={12,11,13,5,6,7};
    vector<int> a2={38,27,43,3,9,82,10};
    merge_sort(a1,0,a1.size()-1);
    merge_sort(a2,0,a2.size()-1);
    cout<<"sorted array 1:"<<endl;
    for (int x:a1){
        cout<<x<<" ";
    }
    cout<<"\nsorted array 2:"<<endl;
    for (int x:a2){
        cout<<x<<" ";
    }
    return 0;
}