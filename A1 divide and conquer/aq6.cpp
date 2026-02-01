//Given the following set of 16 points in a two-dimensional plane: [(9,3), (2,6), (15,3), (5,1), (1,2), (12,4), (7,2), (4,7), (16,5), (3,3), (10,5), (6,4), (14,6), (8,6), (11,1), (13,2)], find the closest pair of points and the minimum Euclidean distance between them using the Divide and Conquer approach


#include<bits/stdc++.h>
using namespace std;
struct point{
    //defining a point 
    double x,y;
};
struct result{
    // result will have points and distance 
    double d;
    point p1,p2;
};
double distance(const point &a,const point &b){//to calculate distance between any 2 points
    return sqrt((a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y));
}
result min_result(const result& a,const result& b){
    return (a.d<b.d)?a:b;//returning result with min distance 
}
result strip_closest(vector<point>& strip, result best){
    sort(strip.begin(),strip.end(),[](point& a, point& b){return a.y<b.y;});// now we will sort the strip based on y as we have x reduced already
    for (int i=0;i<strip.size();i++){
        for (int j=i+1;j<strip.size() && (strip[j].y-strip[i].y <best.d);j++){// here we know best is from the left right thing we already calculated ,and apply same strip logic on y for every i
            double d=distance(strip[j],strip[i]);
            if (d<best.d){
                best={d,strip[j],strip[i]};
            }
        }
    }
    return best;
}
result solve(vector<point> &pts,int low, int high){
    int n=high-low+1;
    if (n<2) return {DBL_MAX,{0,0},{0,0}};// ie if 1 pt for eg , will return empty
    if (n==2) return {distance(pts[low],pts[high]),pts[low],pts[high]};// for 2 points we will directly calculate the distance and return result

    int mid=(low+high)/2;
    point mid_point=pts[mid];

    result l=solve(pts,low,mid);//will return result for left side
    result r=solve(pts, mid+1,high);//right side 

    result m_left_right=min_result(l,r);//answer from both sides

    vector<point> strip;// for cross we will not examine all points , just those points in teh strip
    //liek if the y is 0 then the distance between the points will be the differnce in their x values , so possible candidates 
    for (int i=mid;i>=low;i--){
        if (mid_point.x-pts[i].x>=m_left_right.d){
            break;
        }
        else{
            strip.push_back(pts[i]);
        }
    }
    for (int i=mid+1;i<=high;i++){
        if (pts[i].x-mid_point.x>=m_left_right.d){
            break;
        }
        else{
            strip.push_back(pts[i]);
        }
    }//used 2 loops because already sorted by x
    
    return min_result(m_left_right,strip_closest(strip,m_left_right));
}
result closest_pair(vector<point> &points){
    sort(points.begin(),points.end(),[](const point& a, const point& b){return a.x<b.x;});//solving based on x value first , so that nearest x together
    return solve(points,0,points.size()-1);
}
int main(){
    vector<point> points = {
        {9,3}, {2,6}, {15,3}, {5,1},
        {1,2}, {12,4}, {7,2}, {4,7},
        {16,5}, {3,3}, {10,5}, {6,4},
        {14,6}, {8,6}, {11,1}, {13,2}
    };
    result ans=closest_pair(points);
    cout << "Closest pair: ("<< ans.p1.x << "," << ans.p1.y << ") and ("<< ans.p2.x << "," << ans.p2.y << ")\n";
    cout << "Minimum distance: " << ans.d << endl;
    return 0;
}