#include<iostream>
#include<algorithm>
#include<vector>
#include<array>
#include<utility>
#include<string>

int T;//Number of test cases
std::string s[1009];//All strings, indexed from 1

void solve(int n,int m,const std::string &t){
    std::vector<std::array<int,4>> ops;//Store swap operations
    //Store the positions of each letter in auxiliary strings
    std::vector<std::pair<int,int>> pos[26];
    //Preprocess character positions in s2 to sn
    for(int i=2;i<=n;i++){
        for(int j=0;j<m;j++){
            pos[s[i][j]-'a'].push_back({i,j});
        }
    }
    //Fix s1 from left to right
    for(int i=0;i<m;i++){
        if(s[1][i]==t[i])continue;//Skip correct characters
        //First, search for the needed character in s1
        int j=i+1;
        while(j<m&&s[1][j]!=t[i])j++;
        if(j<m){
            //Type 1: swap two characters within s1
            std::swap(s[1][i],s[1][j]);
            ops.push_back({1,1,i+1,j+1});
            continue;
        }
        //Otherwise, find the character in an auxiliary string
        int c=t[i]-'a';//Convert the target letter to an index
        //Lazy deletion: discard outdated position records
        while(!pos[c].empty()){
            auto [x,k]=pos[c].back();
            if(s[x][k]==t[i])break;//Found a valid position
            pos[c].pop_back();//Remove an outdated record
        }
        //Get and consume a valid position
        auto [x,k]=pos[c].back();
        pos[c].pop_back();
        //Move the needed character to column i
        if(k!=i){
            char old=s[x][i];//Character displaced by the swap
            std::swap(s[x][i],s[x][k]);
            ops.push_back({1,x,i+1,k+1});
            //Record the displaced character's new position
            pos[old-'a'].push_back({x,k});
        }
        //Type 2: transfer the needed character into s1
        std::swap(s[1][i],s[x][i]);
        ops.push_back({2,1,x,i+1});
        //Record the character moved from s1 into the auxiliary string
        pos[s[x][i]-'a'].push_back({x,i});
    }
    //Output total number of operations
    std::cout<<ops.size()<<'\n';
    //Output all operations in order
    for(auto &op:ops){
        std::cout<<op[0]<<' '<<op[1]<<' ' <<op[2]<<' '<<op[3]<<'\n';
    }
}
int main(){
    std::ios::sync_with_stdio(false);//hardware acceleration
    std::cin.tie(nullptr);//hardware acceleration
    std::cout.tie(nullptr);//hardware acceleration
    std::cin>>T;
    while(T--){
        int n,m;//Number of strings and characters per string
        std::cin>>n>>m;
        std::string t;//Target string
        std::cin>>t;
        //Read all strings
        for(int i=1;i<=n;i++)std::cin>>s[i];
        solve(n,m,t);
    }
}
//The brute-force algorithm barely passed all test cases, but it still got AC!
/*

#include<iostream>
#include<algorithm>
#include<vector>
#include<array>

int T;//Number of test cases
std::string s[1009];//All strings, indexed from 1
std::vector<std::array<int,4>> ops;//Store all swap operations

void solve(int n,int m,std::string t){
    ops.clear();//Reset operations for each test case
    //No operations needed if s1 already matches t
    if(s[1]==t){
        std::cout<<0<<'\n';
        return;
    }
    //Fix s1 from left to right
    for(int i=0;i<m;i++){
        if(s[1][i]==t[i])continue;//Skip correct characters
        else{
            bool found=false;
            //First, search for the needed character in s1
            for(int j=i+1;j<m;j++){
                if(s[1][j]==t[i]){
                    std::swap(s[1][i],s[1][j]);
                    ops.push_back({1,1,i+1,j+1});//Type 1: swap within s1
                    found=true;
                    break;
                }
            }
            //If not found, search the other strings
            if(!found){
                for(int j=2;j<=n;j++){
                    for(int k=0;k<m;k++){
                        if(s[j][k]==t[i]){
                            if(k==i){
                                //Same column: swap directly with s1
                                std::swap(s[1][i],s[j][i]);
                                ops.push_back({2,1,j,i+1});
                            }
                            else{
                                //Move the character to column i
                                std::swap(s[j][k],s[j][i]);
                                ops.push_back({1,j,i+1,k+1});

                                //Transfer the character into s1
                                std::swap(s[1][i],s[j][i]);
                                ops.push_back({2,1,j,i+1});
                            }
                            found=true;
                            break;//Stop searching this string
                        }
                    }
                    if(found)break;//Stop searching other strings
                }
            }
        }
    }
    //Output the number of operations
    std::cout<<ops.size()<<'\n';
    //Output each operation in order
    for(int i=0;i<ops.size();i++){
        std::cout<<ops[i][0]<<' '<<ops[i][1]<<' '<<ops[i][2]<<' '<<ops[i][3]<<'\n';
    }
    //Clear strings after processing
    for(int i=1;i<=n;i++)s[i].clear();
}
int main(){
    std::ios::sync_with_stdio(false);//hardware acceleration
    std::cin.tie(nullptr);//hardware acceleration
    std::cout.tie(nullptr);//hardware acceleration
    std::cin>>T;
    while(T--){
        int n,m;//Number of strings and length of each string
        std::cin>>n>>m;
        std::string t;//Target string
        std::cin>>t;
        //Read all strings
        for(int i=1;i<=n;i++)std::cin>>s[i];
        solve(n,m,t);
    }
}                 
*/