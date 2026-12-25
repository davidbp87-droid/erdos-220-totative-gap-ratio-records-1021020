// Erdős #220 finite census: s(k)=sum of squared gaps between totatives of k,
// R(k)=phi(k)s(k)/k^2, exact records for k<=K and s(k) table to 200000.
// Reduction: s(k)=m*F(rad(k))-4 where m=k/rad(k) and F(r) is the cyclic
// squared-gap sum mod r (totative pattern mod k is m repeats of mod rad(k),
// final wrap gap 2 omitted). F(r) computed directly for odd squarefree r by
// marking multiples; F(2r)=4F(r) for odd r (gaps double: odd totatives
// x=2y+1 mod 2r correspond to y in a translate of totatives mod r).
// Usage: ./solver K table.csv T
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
// Exact ratio records R(k)=phi(k)*s(k)/k^2 for k<=K.
// s(k)=m*F(rad(k))-4, m=k/rad(k), F(r)=cyclic squared-gap sum of totatives mod r.
// F computed directly for odd squarefree r<=K by marking multiples; F(2r)=4F(r) for odd r.
int main(int argc,char**argv){
 long K=atol(argv[1]);
 int *spf=calloc(K+1,sizeof(int));
 for(long p=2;p<=K;p++) if(!spf[p]){spf[p]=(int)p; if(p*p<=K) for(long m=p*p;m<=K;m+=p) if(!spf[m])spf[m]=(int)p;}
 spf[1]=1;
 long long *F=calloc(K+1,sizeof(long long));
 long *rad=malloc((K+1)*sizeof(long));
 long *phi=malloc((K+1)*sizeof(long));
 phi[0]=0; if(K>=1)phi[1]=1; rad[1]=1; F[1]=1;
 char *bad=malloc(K+1);
 for(long r=1;r<=K;r++){
   long x=r; long rd=1; long ph=r; int sqf=1; long ps[16];int np=0;
   while(x>1){long p=spf[x]; int c=0; while(x%p==0){x/=p;c++;} if(c>1)sqf=0; rd*=p; ph=ph/p*(p-1); ps[np++]=p;}
   rad[r]=rd; phi[r]=ph;
   if(!sqf) continue;
   if(r%2==0){ F[r]=4*F[r/2]; continue; }
   if(r==1){F[r]=1;continue;}
   memset(bad,0,r);
   for(int i=0;i<np;i++) for(long m=0;m<r;m+=ps[i]) bad[m]=1;
   long prev=-1,first=-1; long long f=0;
   for(long i=0;i<r;i++) if(!bad[i]){if(first<0)first=i; if(prev>=0){long g=i-prev;f+=g*g;} prev=i;}
   long g=first+r-prev; f+=g*g; F[r]=f;
 }
 // records
 __int128 bestnum=0; long long bestden=1; long bestk=0;
 printf("K %ld\n",K);
 for(long k=1;k<=K;k++){
   long rd=rad[k]; long m=k/rd;
   long long s=m*F[rd]-4; if(k==1)s=0;
   __int128 num=(__int128)phi[k]*s; long long den=k*k;
   if(num*bestden > bestnum*den){
     bestnum=num; bestden=den; bestk=k;
     printf("record k %ld phi %ld s %lld ratio %.12f\n",k,phi[k],s,(double)num/(double)den);
     fflush(stdout);
   }
 }
 printf("final_record k %ld ratio %.12f\n",bestk,(double)bestnum/(double)bestden);
 // optional s table to stdout file if argv2
 if(argc>2){
   FILE *out=fopen(argv[2],"w");
   fprintf(out,"k,s,phi\n");
   long T=atol(argv[3]);
   for(long k=1;k<=T;k++){ long rd=rad[k]; long m=k/rd; long long s=(k==1?0:m*F[rd]-4); fprintf(out,"%ld,%lld,%ld\n",k,s,phi[k]); }
   fclose(out);
 }
 return 0;
}
