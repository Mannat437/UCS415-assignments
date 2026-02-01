//You are given an array A consisting of N integers. A subsequence of the array is called good if every pair of elements in the subsequence have an absolute difference of at most 10. Determine the maximum possible length of a good subsequence
#include<bits/stdc++.h>
using namespace std;
// here we are given an array A , a good subsequence is such that every pair in that sequence has absilute differnce of at most 10 , we need to determine the maximum possible length 
int crossSolve(vector<int>& a, int low, int mid, int high){
    // we need to search if any array cross exists 
    vector<int> temp;
    for (int i=low;i<=high;i++){
        temp.push_back(a[i]);
    }// we will first sort the array elements so taht the differnce can be easily found , for that we will create a temporary array tem and push all the elements into temp and sort it 
    sort(temp.begin(),temp.end());
    int ans=1;// 1 can be the minimum length 
    int i=0;
    for (int j=0;j<temp.size();j++){
        while(temp[j]-temp[i]>10){// for every j we are incrementing i till the difference is less than 10 , we dont need to check again for previous i because ,the temp is sorted , also sorting because we are given "subsequence" not "subarray"
            i++;
        }
        ans=max(ans,j-i+1);
    }
    return ans;
}
// here what we are doing is we are dividing the array into smaller parts and searching while coming back , as in merge sort and max subarray sum problem // we can see that either the sequence can be on the left side or the right side or cross , so at each step we return max and answer will be max of all 
int solve(vector<int>& a, int low, int high){
    if (low==high) return 1;// if one element, it is true , we return length 1 
    int mid=low+(high-low)/2;//dividing
    int left_ans=solve(a,low,mid);// solving for left
    int right_ans=solve(a,mid+1,high);//solving for right
    int cross_ans=crossSolve(a, low, mid, high);//checking cross
    return max({left_ans,right_ans,cross_ans});// answer will be the max of all 
}
int main(){
    vector<int> a={1,5,6,7,12,13,15};
    int n=a.size();
    cout<<"answer is "<<solve(a,0,n-1)<<endl;
    return 0;
}