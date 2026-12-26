#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int cmpint(const void*a,const void*b){int x=*(int*)a,y=*(int*)b;return (x>y)-(x<y);}
int main(int argc,char**argv){
 int X=argc>1?atoi(argv[1]):10000000;
 int *spf=malloc((X+1)*sizeof(int));
 for(int i=0;i<=X;i++)spf[i]=i;
 for(int p=2;(long long)p*p<=X;p++) if(spf[p]==p) for(long long m=1LL*p;m<=X;m+=p) if(spf[m]==m)spf[m]=p;
 long long cntH[64]={0},cntHp[64]={0},cnth[64]={0};
 long long sumh=0,sumHp=0; int maxh=0,maxHp=0,argh=0,argHp=0;
 int firsth[64],firstHp[64]; for(int i=0;i<64;i++)firsth[i]=firstHp[i]=-1;
 long long bestnum=0,bestden=1; int bestn=0; /* max Hp/h */
 int divs[4096],dp[4096];
 for(int n=1;n<=X;n++){
   int m=n,primes[16],exps[16],np=0;
   while(m>1){int p=spf[m],e=0;while(m%p==0){m/=p;e++;}primes[np]=p;exps[np]=e;np++;}
   int h=0; int pdp[16];
   for(int i=0;i<np;i++){pdp[i]=1;for(int j=0;j<i;j++)if(primes[i]%primes[j]==1&&pdp[j]+1>pdp[i])pdp[i]=pdp[j]+1;if(pdp[i]>h)h=pdp[i];}
   int nd=1; divs[0]=1;
   for(int i=0;i<np;i++){int cur=nd;long long pw=1;for(int e=1;e<=exps[i];e++){pw*=primes[i];for(int k=0;k<cur;k++)divs[nd++]=divs[k]*(int)pw;}}
   qsort(divs,nd,sizeof(int),cmpint);
   int Hp=0;
   for(int i=0;i<nd;i++){if(divs[i]==1){dp[i]=0;continue;}dp[i]=1;for(int j=0;j<i;j++)if(divs[j]>1&&divs[i]%divs[j]==1&&dp[j]+1>dp[i])dp[i]=dp[j]+1;if(dp[i]>Hp)Hp=dp[i];}
   int H=Hp+(n>1?1:1); if(n==1)H=1;
   cnth[h]++;cntHp[Hp]++;cntH[H]++;sumh+=h;sumHp+=Hp;
   if(h>maxh){maxh=h;argh=n;} if(Hp>maxHp){maxHp=Hp;argHp=n;}
   if(firsth[h]<0)firsth[h]=n; if(firstHp[Hp]<0)firstHp[Hp]=n;
   if(h>0&&(long long)Hp*bestden>bestnum*h){bestnum=Hp;bestden=h;bestn=n;}
 }
 printf("X %d\n",X);
 printf("sum_h %lld sum_Hprime %lld\n",sumh,sumHp);
 printf("max_h %d argmax_h %d max_Hprime %d argmax_Hprime %d\n",maxh,argh,maxHp,argHp);
 printf("max_ratio_Hprime_over_h %lld/%lld at_n %d\n",bestnum,bestden,bestn);
 for(int k=0;k<64;k++)if(cnth[k])printf("count_h %d %lld first %d\n",k,cnth[k],firsth[k]);
 for(int k=0;k<64;k++)if(cntHp[k])printf("count_Hprime %d %lld first %d\n",k,cntHp[k],firstHp[k]);
 for(int k=0;k<64;k++)if(cntH[k])printf("count_H_incl1 %d %lld\n",k,cntH[k]);
 return 0;
}
