#include<iostream>
#include<algorithm>
int t;//Number of test cases
int a[200009];//Original array
long long next[200009];//Next available position for each remainder group
bool seen[200009];//Whether a remainder group has been initialized
void solve(int n,int k){
    //Each test case must start with fresh states
    std::fill(next,next+200009,0);
    std::fill(seen,seen+200009,false);
    std::sort(a,a+n);//Sorting allows us to process numbers greedily
    long long ans=0;//Total number of operations
    if(k>0){
        //Positive k:process from smallest to largest
        for(int i=0;i<n;i++){
            int r=a[i]%k;//Numbers with different remainders never collide
            if(a[i]>=next[r]){
                //Current number is available,so keep it unchanged
                next[r]=a[i]+k;
            }
            else{
                //Move directly to the next available position
                ans+=(next[r]-a[i])/k;
                next[r]+=k;//Reserve the next position in this group
            }
        }
        std::cout<<ans<<'\n';
    }
    else{
        int realk=-k;//Use the absolute value for grouping and counting
        //Negative k:process from largest to smallest
        for(int i=n-1;i>=0;i--){
            int r=a[i]%realk;
            if(!seen[r]){
                //First number in this group can stay unchanged
                seen[r]=true;
                next[r]=a[i]-realk;
                continue;
            }
            if(a[i]<=next[r]){
                //Current number is available,so keep it unchanged
                next[r]=a[i]-realk;
            }
            else{
                //Move downward to the next available position
                ans+=(a[i]-next[r])/realk;
                next[r]-=realk;//Reserve the next smaller position
            }
        }
        std::cout<<ans<<'\n';
    }
}

int main(){
    std::ios::sync_with_stdio(false);//hardware acceleration
    std::cin.tie(nullptr);//hardware acceleration
    std::cout.tie(nullptr);//hardware acceleration

    std::cin>>t;
    while(t--){
        int n,k;//n=Array size,k=Change applied in each operation
        std::cin>>n>>k;
        for(int i=0;i<n;i++)std::cin>>a[i];
        solve(n,k);
    }
}