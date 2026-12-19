#include<iostream>
#include<algorithm>
int t,k;//t=the numbers of test cases. k=0:output if could be applied. k=1:output the string
std::string s;//the output string
bool is_odd_o=false;//the bool that switch cases after the number of O changed
void solve(int n,std::string input){//answer here
    for(int i=n-1;i>=0;i--){
        if(!is_odd_o){
            if(input[i]=='M')s.push_back('M');//push 'M' into the output
            if(input[i]=='O')s.push_back('O'),is_odd_o=true;//push 'O', but anything after this need a flip as the odd number of 'O'
        }
        else{
            if(input[i]=='M')s.push_back('O'),is_odd_o=false;//because of th odd number of 'O', we flipped everything. However, output got an 'O', which reset the bool as even
            else s.push_back('M');//This time we do not need to flip the bool as the output only has 'M'
            
        }
    }
    std::reverse(s.begin(),s.end());//reverse cause it is easier.
    std::cout<<"YES"<<std::endl;//because we backtrack through the code, actually the string was guaranteed true.
    if(k==1)std::cout<<s<<std::endl;
    is_odd_o=false;
    s="";
}
int main(){
    std::ios::sync_with_stdio(true);//hardware accelleration
    std::cin.tie(nullptr);//hardware accelleration
    std::cout.tie(nullptr);//hardware accelleration
    std::cin>>t>>k;
    while(t--){
        int n;//n=size of input
        std::string input;//input=the intended special moo.
        std::cin>>n>>input;
        solve(n,input);
    }
}