//The comment is written by [Number 1 salesman 1997] SPAMTON G SPAMTON as 1225
//KROMER=Moonies in the question
#include<iostream>
#include<algorithm>
#include<limits.h>//[LLONG_MAX]
int n,q;//n=[DEAL number],q=[REQUEST]
int a[100009];//[MILK*2^i=DELICIOUS KROMER*a[i]]
int limit;//[tRash_hEap_discard.exe]
void KROMER(int x){//[LEAST krOmer]
    long long spent=0;//[The amount of KROMER used][Because the BIG SHOT Numbers that exceeded 2^31-1,which is INT_MAX[32-BIT LIMIT][Even if you somehow got 512GB of RAM, this could never DEAL properly]]
    long long best=LLONG_MAX;//[The BEST DEAL][need to start BIG because the LESSER the deal is, the Better.]
    int remain=x;//[The remaining Milk Buckets]
    for(int i=limit-1;i>=0;i--){//[REVERSE for HIGHEST MILK NUMBER< which is CHEAPER]
        long long count=remain/(1LL<<i);//[BINARY DEAL] Buy as many 2^i buckets as possible without exceeding remain
        spent+=count*a[i];//[KROMER ALREADY SPENT]
        remain%=1LL<<i;//[MILK STILL REQUIRED]
        if(remain>0)best=std::min(best,spent+a[i]);//[ROUND UP] One more deal covers all remaining buckets
        else{
            best=std::min(best,spent);//[Dealmaker,Everything smaller would be LESS EFFICIENT]
            break;
        }
        //[IGNORE the remain<0,as it will never do this, because remain>=0 is always true]
    }
    std::cout<<best<<std::endl;//Output KROMER.exe
}
int main(){//EMAIL IN DISGUISE
    std::ios::sync_with_stdio(false);//[hardware acceleration]
    std::cin.tie(nullptr);//[hardware acceleration]
    std::cout.tie(nullptr);//[hardware acceleration]
    std::cin>>n>>q;//[DELICIOUS KROMER]
    limit=std::min(n,31);//[MAXINUM x=10^9, n<2^31, discard other tRasH Heap as lImIted Time Deal]
    for(int i=0;i<n;i++)std::cin>>a[i];//[TRANSMIT KROMER]
    //[ANTI-CHEAT] A bigger deal must cost no more than two smaller deals
    for(int i=1;i<limit;i++)a[i]=std::min(a[i],2*a[i-1]);
    while(q--){
        int x;//x=[KPI OF miLk]
        std::cin>>x;//[TrASH HEAP]
        KROMER(x);//[KROMER]
    }
    return 0;//[GMAIL FILTER]
}