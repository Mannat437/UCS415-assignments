//The war between CCG and ghouls is rising in Tokyo, Kaneki being king of ghouls is working hard to win this war. Touka has given a very important chest to Kaneki which will increase his ghoul army’s power significantly and might win them the war. But to open the chest Kaneki must solve a puzzle that is engraved on the lock of the chest.Kaneki has N rectangles of width W and height H. Kaneki wants to fit all these rectangles in a square, (Rectangle cannot be rotated) also he doesn’t want this square to be big so that his all resources will be wasted in the square instead of war. Kaneki doesn’t have time to solve this puzzle as he is too busy fighting CCG operatives so he has asked for your help, you being a brilliant programmer Kaneki is sure you will be able to solve this puzzle and might treat you to world-famous anteiku’s coffee. The first line of input will contain one integer T containing the number of test cases in the input, For the next T lines, each line contains three integers N, H, and W respectively. You need to find the minimum size of the square that will be able to fill all n rectangles in it

#include<bits/stdc++.h>
using namespace std;
long long min_square_side(long long N,long long H, long long W){
    // here we will define the search space , min square side will be when only one rect is there , max side will be when all rectangles are placed in a line 
    long long low=max(W,H);
    long long high=max(N*H,N*W);
    long long ans=high;
    while(low<=high){
        long long mid=low+(high-low)/2;
        if (((mid/W)*(mid/H))>=N){
            ans=mid;
            high=mid-1;
        }
        else{
            low=mid+1;
        }
    }
    return ans;
}
int main(){
    long long N,H,W;
    cout<<"enter the number of rectangles, height , width of each"<<endl;
    cin>>N>>H>>W;
    cout<<"minimum side of square required is "<<min_square_side(N,H,W)<<endl;
    return 0;
}