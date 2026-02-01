//You are given an array A of N integers. You perform this operation N-2 times: For each contiguous subarray of odd size greater than 2, you find the median of each subarray(Say medians obtained in a move are M1, M2, M3, ..., Mk). In each move, you remove the first occurrence of value min(M1, M2, M3, ..., Mk) from the original array. After removing the element the array size reduces by 1 and no void spaces are left. For example, if we remove element 2 from the array {1, 2, 3, 4}, the new array will be {1, 3, 4}. Print a single integer denoting the sum of numbers that are left in the array after performing the operations
#include<bits/stdc++.h>
using namespace std;
int FindMin(vector<int>& a, int low, int high){
    if (low==high) return a[low];
    int mid=(low+high)/2;
    int lmin=FindMin(a,low,mid);
    int rmin=FindMin(a,mid+1,high);
    return min(lmin,rmin);
}
int FindMax(vector<int>& a, int low, int high){
    if (low==high) return a[low];
    int mid=low+(high-low)/2;
    int lmax=FindMax(a,low,mid);
    int rmax=FindMax(a,mid+1,high);
    return max(lmax,rmax);
}
int solve(vector<int>& a,int n){
    int mn=FindMin(a,0,n-1);
    int mx=FindMax(a,0,n-1);
    return mx+mn;
}
//basically we need ot find the sum of numbers left after removing medians n-2 times, ie 2 numbers will be left in the end(smallest and the largest) we need to return their sum
int main(){
    vector<int> a={2,3,4,1,5,6,3,6,7,8,9};
    int ans=solve(a,a.size());
    cout<<"answer is "<<ans<<endl;
    return 0;
}