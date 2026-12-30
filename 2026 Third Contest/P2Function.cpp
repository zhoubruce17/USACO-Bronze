#include<iostream>
int t;//t=the number of cases
long long ans;//The answer
std::string s[100009];//The String for the numbers of each cases
void solve(int i){
    bool is_binary=false;//To see whether we need to change the number into a string of 1 and 0
    for(int j=0;j<s[i].size();j++){
        if((s[i][j]-'0')%2==0&&s[i][j]!='0')s[i][j]='0',is_binary=true;//The digit is even, change to 0
        else if((s[i][j]-'0')%2==1&&s[i][j]!='1')s[i][j]='1',is_binary=true;//The digit is odd, change to 1
    }
    if(is_binary)ans++;//One operation
    long long b=0,half=0;//b=The Binary value of the current 1,0 string if it is in base 2; half= half of b;
    for(int j=0;j<s[i].size();j++){
        half=b;//before b change, the original will always be half of the new one
        b=(b*2+(s[i][j]-'0'))%1000000007;//Adding each digit once and formed a number
    }
    ans=(ans+b+half)%1000000007;//Ans value
    std::cout<<ans<<std::endl;
    ans=0;
}
int main(){
    std::ios::sync_with_stdio(false);//hardware acceleration
    std::cin.tie(nullptr);//hardware acceleration
    std::cout.tie(nullptr);//hardware acceleration
    std::cin>>t;
    for(int i=0;i<t;i++){
        std::cin>>s[i];
        solve(i);
    }
}