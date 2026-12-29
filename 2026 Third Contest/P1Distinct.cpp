#include<iostream>
#include<algorithm>
int t;//t=test case number
int a[200009];//The number of the sequence
long long next[200009];//The next numbers for all possible remainders for example, if a[1]=1, k=3, next[1]=1+3=4;
bool seen[200009];
void solve(int n,int k){
    std::fill(next,next+200009,0);
    std::fill(seen,seen+200009,false);
    std::sort(a,a+n);
    long long ans=0;
    if(k>0){
        for(int i=0;i<n;i++){
            int r=a[i]%k;
            if(a[i]>=next[r])next[r]=a[i]+k;
            else{
                ans+=(next[r]-a[i])/k;
                next[r]+=k;
            }
        }
        std::cout<<ans<<std::endl;
    }
    else{
       for(int i=n-1;i>=0;i--){
            int realk=-k;
            int r=a[i]%realk;
            if(!seen[r]){
                seen[r]=true;
                next[r]=a[i]-realk;
                continue;
            }
            if(a[i]<=next[r])next[r]=a[i]-realk;
            else{
                ans+=(a[i]-next[r])/realk;
                next[r]-=realk;
            }
        }
        std::cout<<ans<<std::endl; 
    }
}
int main(){
    std::ios::sync_with_stdio(false);//hardware acceleration
    std::cin.tie(nullptr);//hardware acceleration
    std::cout.tie(nullptr);//hardware acceleration
    std::cin>>t;
    while(t--){
        int n,k;//n=the initial range of the set[1,2*10^5],k=the amount of a[i] increases,as new a[i]=a[i]+k
        std::cin>>n>>k; 
        for(int i=0;i<n;i++)std::cin>>a[i];
        solve(n,k);
    }
}