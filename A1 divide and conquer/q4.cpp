//You are given a 1D array that may contain both positive and negative integers, and find the sum of a contiguous subarray of numbers which has the largest sum. For example, if the given array is {-2, -5, 6, -2, -3, 1, 5, -6}, then the maximum subarray sum is 7.


#include<bits/stdc++.h>
using namespace std;
int max_crossing_sum(vector<int>& arr, int low, int mid, int high){
    int sum=0;
    int lsum=INT_MIN;
    for (int i=mid;i>=low;i--){
        sum+=arr[i];
        lsum=max(lsum,sum);
    }
    sum=0;
    int rsum=INT_MIN;
    for (int i=mid+1;i<=high;i++){
        sum+=arr[i];
        rsum=max(rsum,sum);
    }
    return lsum+rsum;
}
//what we are doing is , we know that either the required subarray will be entirely on left or right or crossing , so we calculate 3 sums and return max of these at each step , eventually leadung ot optimal solution
int max_subarray_sum(vector<int>& arr, int low, int high){
    if (low==high) return arr[low];
    int mid=low+(high-low)/2;
    return max({max_subarray_sum(arr,low,mid),max_subarray_sum(arr,mid+1,high),max_crossing_sum(arr,low,mid,high)});
}
int main(){
    vector<int> arr={-2,-5,6,-2,-3,1,5,-6};
    int n=arr.size();
    int s=max_subarray_sum(arr,0,n-1);
    cout<<"answer is "<<s<<endl;
    return 0;
}