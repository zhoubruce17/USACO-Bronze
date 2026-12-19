#include<iostream>
#include<algorithm>
int cord[509][509],beauty[509][509];
int n,k,q;//n=field size, k=camera size, q=case numbers
int ans=0;//we need to store the answers.
int solve(int r,int c,int v){
    int d=cord[r][c];
    cord[r][c]=v;
    for(int i=1;i<=k;i++){
        for(int j=1;j<=k;j++){
            if(r-k+i>=1&&r-k+i<=n-k+1&&c-k+j>=1&&c-k+j<=n-k+1){
                beauty[r-k+i][c-k+j]+=cord[r][c]-d;
                ans=std::max(ans,beauty[r-k+i][c-k+j]);
            }
        }
    }
    return ans;
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
    std::cin>>n>>k>>q;
    while(q--){
        int r,c,v;//r=rows for a corner of the cow, c= colomns, v=new beauty
        std::cin>>r>>c>>v;
        ans=solve(r,c,v); 
        std::cout<<ans<<std::endl;
    }
}