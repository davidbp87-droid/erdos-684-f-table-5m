#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
// exact: u(n,k)=prod_{p<=k} p^{v_p(C(n,k))}, v_p = #{a>=1: n mod p^a < k mod p^a}
// f(n)=least k in [1,n] with u(n,k)>n^2, or -1. Integer arithmetic with cap.
int main(int argc,char**argv){
 int N=atoi(argv[1]);
 int KMAX=500;
 int iscomp[501]={0}; int primes[100],np=0;
 for(int i=2;i<=KMAX;i++)if(!iscomp[i]){primes[np++]=i;for(int j=i*i;j<=KMAX;j+=i)iscomp[j]=1;}
 struct{int q,p;} pp[10000];int npp=0;
 for(int i=0;i<np;i++){long q=primes[i];while(q<=N){pp[npp].q=(int)q;pp[npp].p=primes[i];npp++;if(q>N/primes[i])break;q*=primes[i];}}
 int *f=malloc((N+1)*sizeof(int));
 double bestratio=0;int bestn=0,bestf=0,maxf=0,maxn=0,undef=0,lastundef=0;
 for(int n=1;n<=N;n++){
   long long cap=(long long)n*n;
   int fn=-1;
   int klim=n<KMAX?n:KMAX;
   for(int k=1;k<=klim;k++){
     long long u=1;
     for(int i=0;i<npp;i++){
       if(pp[i].p>k)continue;
       int q=pp[i].q;
       if(n%q < k%q){
         if(u>cap/pp[i].p){u=cap+1;break;}
         u*=pp[i].p;
       }
     }
     if(u>cap){fn=k;break;}
   }
   f[n]=fn;
   if(fn<0){undef++;lastundef=n;continue;}
   if(fn>maxf){maxf=fn;maxn=n;printf("maxf record n=%d f=%d\n",n,fn);fflush(stdout);}
   double r=fn/log((double)n);
   if(n>=3&&r>bestratio){bestratio=r;bestn=n;bestf=fn;printf("ratio record n=%d f=%d ratio=%.8f\n",n,fn,r);fflush(stdout);}
 }
 printf("DONE N=%d maxf=%d at %d bestratio=%.8f at n=%d f=%d undef=%d lastundef=%d\n",N,maxf,maxn,bestratio,bestn,bestf,undef,lastundef);
 if(argc>2){FILE*out=fopen(argv[2],"wb");fwrite(f,sizeof(int),N+1,out);fclose(out);}
 // distribution
 int hist[501]={0};for(int n=1;n<=N;n++)if(f[n]>=0)hist[f[n]]++;
 for(int k=0;k<=maxf;k++)if(hist[k])printf("hist f=%d count=%d\n",k,hist[k]);
 return 0;
}
