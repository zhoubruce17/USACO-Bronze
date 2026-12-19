#include<iostream>
typedef long long ll;
void cnt(ll &A,ll &B,ll ca,ll cb,ll fa,ll x){
    A+=B/cb*ca;
    B=B%cb;
    if(A>=fa){
        std::cout<<0<<std::endl;
        return;
    }
    if(ca>cb){
        x+=cb-B-1+fa-A;
    }
    else{
        x+=cb-B-1;
        x+=(fa-A-1)/ca*cb+(fa-A-1)%ca+1;
    }
    std::cout<<x<<std::endl;
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
    int t;
    std::cin>>t;
    while(t--){
        long long A,B,ca,cb,fa,x=0;
        std::cin>>A>>B>>ca>>cb>>fa;
        cnt(A,B,ca,cb,fa,x);
    }
    return 0;
}