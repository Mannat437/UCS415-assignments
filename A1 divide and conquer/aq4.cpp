//You are given a sequence A of length n and a number k. A number A[l] is special if there exists a contiguous subarray that contains exactly k numbers that are strictly greater thanA[l]. The specialty of a sequence is the sum of special numbers that are available in the sequence. Your task is to determine the specialty of the provided sequence

#include<bits/stdc++.h>
using namespace std;
int count_greater(vector<int> &a, int l , int h,int val){
    int cnt=0;
    for (int i=l;i<=h;i++){
        if (a[i]>val) cnt++;
    }
    return cnt;
}
vector<bool> solve(vector<int>& a, int l,int r,int k){
    if (l==r){//if only one element then it is special only if k==0
        vector<bool> res(1,false);
        if (k==0) res[0]=true;
        return res;
    }
    int mid=(l+r)/2;
    vector<bool> left=solve(a,l,mid,k);
    vector<bool> right=solve(a,mid+1,r,k);
    vector<bool> result(r-l+1,false);//after checking for left and right we will check for cross subarrays, like it may be possible that the elements becomes special because of elements on both left and right
    for (int i=l;i<=mid;i++){
        result[i-l]=left[i-l];
    }
    for (int i=mid+1;i<=r;i++){
        result[i-l]=right[i-(mid+1)];
    }
    //this result vector contains the prev results and will be updated for cross
    for (int i=l;i<=r;i++){
        if (result[i-l]) continue;// ie element already marked as special
        int left_greater=count_greater(a,l,i-1,a[i]);
        int right_greater=count_greater(a,i+1,r,a[i]);
        if (left_greater+right_greater>=k){
            result[i-l]=true;// ie total elements on sides that are greater than el
        }
    }
    return result;
}
// we need to return the sum of special numbers (having k numbers greater than it ) , here contiguous is just for confusing , we need ot see whwther any subarray exists , so what we are doing is checking recursively for special elements and marking it as special
int main(){
    int n, k;
    cout<<"enter the number of elements :";
    cin>>n;
    cout<<"enter the value of k:";
    cin>>k;
    vector<int> A(n);
    for (int i=0;i<n;i++){
        cout<<"enter the "<<i+1<< " element:";
        cin>>A[i];
    }
    vector<bool> check_special=solve(A,0,n-1,k);//will keep track of special elements
    long long speciality=0;
    for (int i=0;i<n;i++){
        if (check_special[i]){
            speciality+=A[i];
        }
    }
    cout<<"speciality is:"<<speciality<<endl;
    return 0;
}