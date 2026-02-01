//You have an array A of length N. You have to divide the array into at-most M consecutive segments such that the maximum bitwise OR of these segments is minimum. Find the minimum possible maximum Bitwise OR of these segments if you divide optimally
#include<bits/stdc++.h>
using namespace std;
//here we need to minimize the maximum bitwise or of the segments we divide our array into , ie suppose we are given an array A and an integer m which means , we can divde the array into at most m segments 
bool canDivide(vector<int>& a, int m, int max_allowed_value){
    // here this function is used to check whether the max_allowed_value can be present if we have at most m segments
    int segments=1;// inititially 1 segment
    int curr_or=0;// starting with 0 as 0|num=num
    for(int x:a){
        if ((curr_or|x )<= max_allowed_value){
            curr_or|=x;//we can increase the value of or 
        }
        else{
            segments++;//the max_allowed value of a segment has surpassed, so we need to increase the segments and calculate the or for next segment , because we are assuming that the max bitwise or of the segments is the value given in the function 
            curr_or=x;// startig with x ,as in next iteration we will be at the next element
        }
        if (segments>m) return false;// the array is not covered yet
    }
    return true;
}
// here what we are doing is , we first find the range of bitwise or that can be present in the array , we know max bitwise or is the bitwise or of all the elements in the array , and min bitwise or is the largest element in the array itself , so this will become our search space
int minMaxOr(vector<int>& a,int m){
    int low=0,high=0;
    for (int x:a){
        low=max(low,x);
        high|=x;
    }// search space defined [low, high]
    int ans=high;//assuming the answer to be high or the max value of bitwise or , then we will divide the search space iteratively till we get the required ans
    while(low<=high){
        int mid=low+(high-low)/2;
        if (canDivide(a,m,mid)){
            // if this return true, that means the array can be divided into at most m segments such that max bitwise or is mid , so mid can be the answer , and we search for smaller value from search space 
            ans=mid;
            high=mid-1;
        }else{
            low=mid+1;//if false we need to search in the right side 
        }
    }
    return ans;
}
int main(){
    vector<int> a={1,2,3,4};
    int m=2;
    int ans=minMaxOr(a,m);
    cout<<"required minimum maximum bitwise or is "<<ans<<endl;
    return 0;
}