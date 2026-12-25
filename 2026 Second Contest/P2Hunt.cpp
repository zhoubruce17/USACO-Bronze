#include<iostream>
#include<algorithm>
int n,k;//n=the number of positions,k=the number of mooves
int ans=0;//The maximum score
int ways=0;//The number of boards that achieve the maximum score
int cnt[21][21][21];//The number of identical mooves
int sum[(1<<20)+6];//After SOS DP,sum[mask] is the score of this board
void preprocess(){
    //Convert each MOO condition into four simpler conditions using inclusion-exclusion
    //MOO=M??-MM?-M?M+MMM (? means either M or O)
    //In every mask,1=M and 0=O

    for(int xi=1;xi<=n;xi++){
        for(int yi=1;yi<=n;yi++){
            for(int zi=yi+1;zi<=n;zi++){
                if(cnt[xi][yi][zi]==0)continue;
                int xMask=1<<(xi-1);//Only xi must be M
                int xyMask=xMask|(1<<(yi-1));//Both xi and yi must be M
                int xzMask=xMask|(1<<(zi-1));//Both xi and zi must be M
                int xyzMask=xyMask|(1<<(zi-1));//All three positions must be M
                //Inclusion-exclusion: add valid candidates,remove invalid ones
                sum[xMask]+=cnt[xi][yi][zi];//M??
                sum[xyMask]-=cnt[xi][yi][zi];//-MM?
                sum[xzMask]-=cnt[xi][yi][zi];//-M?M
                sum[xyzMask]+=cnt[xi][yi][zi];//+MMM
            }
        }
    }
}

void solve(){
    //SOS DP:sum[mask] becomes the sum of contributions from all its submasks
    //A board satisfies a condition if it contains all the required M positions
    for(int bit=0;bit<n;bit++){
        for(int mask=0;mask<(1<<n);mask++){
            if(mask&(1<<bit)){
                sum[mask]+=sum[mask^(1<<bit)];//Remove this bit and inherit its contributions
            }
        }
    }
    //Every board's score has already been calculated
    for(int mask=0;mask<(1<<n);mask++){
        int score=sum[mask];
        if(ans<score)ans=score,ways=1;//Found a new maximum
        else if(ans==score)ways++;//Another board achieves the same maximum
    }
    std::cout<<ans<<' '<<ways;
}

int main(){
    std::ios::sync_with_stdio(false);//hardware acceleration
    std::cin.tie(nullptr);//hardware acceleration
    std::cout.tie(nullptr);//hardware acceleration
    std::cin>>n>>k;
    for(int i=0;i<k;i++){
        int xi,yi,zi;
        std::cin>>xi>>yi>>zi;
        if(yi>zi)std::swap(yi,zi);//y and z are interchangeable because both must be O
        cnt[xi][yi][zi]++;//Count repeated mooves
    }

    preprocess();//Build the contributions using inclusion-exclusion
    solve();//Use SOS DP to calculate every score and find the answer
}
/*  This is the more unefficient way to do this problem, which lead to one TLE
#include<iostream>
#include<vector>
#include<algorithm>
int n,k;//n=the size of the string,k=the number of "mooves"
int ans;//ans=the answer of the max score
int cnt[21][21][21];//The count for the different type of mooves
bool first,second,third;
int ways=0;//ways=different ways to achieve the max score
void solve(){//answer here(Actually we do not need the string here as we only need a number)
     for(int mask=0;mask<1<<n;mask++){//the branches of different situations,mask is a quick ststus of the board. because the binary code fo mask(such as 9=01001 is OMOOM)
        int score=0;//the current score
        for(int xi=1;xi<=n;xi++){
            first = (mask & (1 << (xi - 1))) != 0;
            if(!first)continue;
            for(int yi=1;yi<=n;yi++){
                second = (mask & (1 << (yi - 1))) == 0;
                if(!second)continue;
                for(int zi=yi+1;zi<=n;zi++){
                    if(cnt[xi][yi][zi]==0)continue;
                    third = (mask & (1 << (zi - 1))) == 0;
                    if(third)score+=cnt[xi][yi][zi];
                }
            }
        }
        if(ans<score)ans=score,ways=1;//updayting the answer and the ways each time
        else if(ans==score)ways++;//As the score is the same, it is just another way.
    }
        std::cout<<ans<<' '<<ways;
}
int main(){
    std::ios::sync_with_stdio(false);//hardware acceleration
    std::cin.tie(nullptr);//hardware acceleration
    std::cout.tie(nullptr);//hardware acceleration
    std::cin>>n>>k;
    for(int i=0;i<k;i++){
        int xi,yi,zi;//The number of three characters that are chosed in on moove, in order xi,yi,zi.
        std::cin>>xi>>yi>>zi;
        if(yi>zi)std::swap(yi,zi);//We swapped the input, as input 1 2 3 is idendical to input 1 3 2.
        cnt[xi][yi][zi]++;//We counted the numbers of the same inputs such as 1 2 3.
    }
    solve();
}
*/