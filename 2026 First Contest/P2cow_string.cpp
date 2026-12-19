#include<iostream>
int b[1000009];
std::string a[100009];
void solve(std::string s,int t,int k,int n){
    if(n%2!=0){
        std::cout<<"-1"<<std::endl;
        return;
    }
    else{
        for(int i=0;i<s.size()/3;i++){
            a[i]=s.substr(3*i,3);
        }
        bool is_same=true;
        for(int i=0;i<n/2;i++){
            if(a[i]!=a[i+n/2])is_same=false;
        }
        if(is_same){
            std::cout<<"1"<<std::endl;
            for(int i=0;i<3*n;i++){
                if(i!=3*n-1)std::cout<<"1 ";
                else std::cout<<"1";
            }
            std::cout<<std::endl;
        }
        else {
            std::cout<<"2"<<std::endl;
            for(int i=0;i<n/2;i++){
                if(a[i][0]=='C'){
                    if(a[i+n/2][0]=='W')b[3*i+2]=1,b[3*(i+n/2)]=1;
                    if(a[i+n/2][0]=='O')b[3*i]=1,b[3*(i+n/2)+2]=1;
                }
                if(a[i][0]=='W'){
                    if(a[i+n/2][0]=='C')b[3*i]=1,b[3*(i+n/2)+2]=1;
                    if(a[i+n/2][0]=='O')b[3*i+2]=1,b[3*(i+n/2)]=1;
                }
                if(a[i][0]=='O'){
                    if(a[i+n/2][0]=='W')b[3*i]=1,b[3*(i+n/2)+2]=1;
                    if(a[i+n/2][0]=='C')b[3*i+2]=1,b[3*(i+n/2)]=1;
                }
            }
            for(int i=0;i<3*n;i++){
                if(b[i]==0)b[i]=2;
            }
            for(int i=0;i<3*n;i++){
                if(i!=3*n-1)std::cout<<b[i]<<' ';
                else std::cout<<b[i];
            }
            std::cout<<std::endl;
            for(int i=0;i<3*n;i++)b[i]=0;
        }
    }
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
    int t,k;
    std::cin>>t>>k;
    while(t--){
        int n;
        std::cin>>n;
        std::string s;
        std::cin>>s;
        solve(s,t,k,n);
    }
}