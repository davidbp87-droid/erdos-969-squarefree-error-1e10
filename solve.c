#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef struct{uint64_t n; uint64_t Q; long double E; long double norm; int pre;} Cand;
static void upd_max(Cand*best,Cand*second,Cand c){
 if(c.norm>best->norm){*second=*best;*best=c;} else if(c.norm>second->norm && c.n!=best->n){*second=c;}
}
static void upd_min(Cand*best,Cand*second,Cand c){
 if(c.norm<best->norm){*second=*best;*best=c;} else if(c.norm<second->norm && c.n!=best->n){*second=c;}
}
int main(int argc,char**argv){
 uint64_t N=argc>1?strtoull(argv[1],NULL,10):10000000000ull;
 const char*out=argc>2?argv[2]:"results.json";
 uint32_t sq=(uint32_t)sqrt((double)N)+1;
 char*comp=calloc(sq+1,1); uint32_t*bp=malloc((sq+1)*sizeof(uint32_t)); int nbp=0;
 for(uint32_t i=2;i<=sq;i++) if(!comp[i]){bp[nbp++]=i; if((uint64_t)i*i<=sq) for(uint64_t j=(uint64_t)i*i;j<=sq;j+=i)comp[j]=1;}
 const long double c=6.0L/(acosl(-1.0L)*acosl(-1.0L));
 const uint32_t B=1<<20; unsigned char*seg=malloc(B);
 uint64_t Q=0;
 Cand maxE={0,0,-1e30L,0,0},minE={0,0,1e30L,0,0};
 Cand maxN={0,0,0,-1e30L,0},maxN2={0,0,0,-1e30L,0},minN={0,0,0,1e30L,0},minN2={0,0,0,1e30L,0};
 // decade snapshots at 10^k
 typedef struct{uint64_t x,Q; Cand maxE,minE,maxN,minN;} Snap;
 Snap snaps[16]; int nsn=0; uint64_t nextsnap=10;
 for(uint64_t low=1; low<=N; ){
   uint64_t high=low+B-1; if(high>N)high=N; uint32_t sz=(uint32_t)(high-low+1);
   memset(seg,0,sz);
   for(int i=0;i<nbp;i++){uint64_t p=bp[i]; uint64_t pp=p*p; if(pp>high)break; uint64_t rem=low%pp; uint64_t start=rem?low+(pp-rem):low; for(uint64_t j=start;j<=high;j+=pp)seg[j-low]=1;}
   for(uint32_t i=0;i<sz;i++){
     uint64_t n=low+i; uint64_t Qprev=Q;
     int sf=!seg[i]; if(sf)Q++;
     double Ed=(double)Q-0.6079271018540266286632767792583658334262*(double)n;
     double fourth_d=sqrt(sqrt((double)n));
     double norm_d=Ed/fourth_d;
     if(Ed>(double)maxE.E-1e-3 || Ed<(double)minE.E+1e-3 || norm_d>(double)maxN.norm-1e-7 || norm_d<(double)minN.norm+1e-7){
       long double E=(long double)Q-c*(long double)n;
       long double fourth=powl((long double)n,0.25L);
       Cand cur={n,Q,E,E/fourth,0};
       if(E>maxE.E)maxE=cur;
       if(E<minE.E)minE=cur;
       upd_max(&maxN,&maxN2,cur);
       upd_min(&minN,&minN2,cur);
     }
     double Epre_d=Ed-(sf?1.0:0.0);
     double normpre_d=Epre_d/fourth_d;
     if(Epre_d<(double)minE.E+1e-3 || normpre_d<(double)minN.norm+1e-7){
       long double Epre=(long double)Qprev-c*(long double)n;
       long double fourth=powl((long double)n,0.25L);
       Cand pre={n,Qprev,Epre,Epre/fourth,1};
       if(Epre<minE.E)minE=pre;
       upd_min(&minN,&minN2,pre);
     }
     if(n==nextsnap){
       snaps[nsn].x=n;snaps[nsn].Q=Q;snaps[nsn].maxE=maxE;snaps[nsn].minE=minE;snaps[nsn].maxN=maxN;snaps[nsn].minN=minN;nsn++;
       if(nextsnap<=N/10)nextsnap*=10; else nextsnap=UINT64_MAX;
     }
   }
   if(high==N)break; low=high+1;
 }
 FILE*f=fopen(out,"w"); if(!f){perror("out");return 1;}
 fprintf(f,"{\n\"problem\":969,\"N\":%llu,\"Q_N\":%llu,\"c\":%.18Lf,\n",(unsigned long long)N,(unsigned long long)Q,c);
 #define PR(name,cand) fprintf(f,"\"%s\":{\"n\":%llu,\"Q\":%llu,\"E\":%.12Lf,\"norm\":%.15Lf,\"pre_jump\":%d},\n",name,(unsigned long long)(cand).n,(unsigned long long)(cand).Q,(cand).E,(cand).norm,(cand).pre)
 PR("max_E",maxE); PR("min_E",minE); PR("max_norm",maxN); PR("min_norm",minN);
 fprintf(f,"\"decades\":[");
 for(int i=0;i<nsn;i++){
   fprintf(f,"%s{\"x\":%llu,\"Q\":%llu,\"max_E\":{\"n\":%llu,\"Q\":%llu,\"E\":%.12Lf,\"pre_jump\":%d},\"min_E\":{\"n\":%llu,\"Q\":%llu,\"E\":%.12Lf,\"pre_jump\":%d},\"max_norm\":{\"n\":%llu,\"Q\":%llu,\"norm\":%.15Lf,\"pre_jump\":%d},\"min_norm\":{\"n\":%llu,\"Q\":%llu,\"norm\":%.15Lf,\"pre_jump\":%d}}",
   i?",":"",(unsigned long long)snaps[i].x,(unsigned long long)snaps[i].Q,
   (unsigned long long)snaps[i].maxE.n,(unsigned long long)snaps[i].maxE.Q,snaps[i].maxE.E,snaps[i].maxE.pre,
   (unsigned long long)snaps[i].minE.n,(unsigned long long)snaps[i].minE.Q,snaps[i].minE.E,snaps[i].minE.pre,
   (unsigned long long)snaps[i].maxN.n,(unsigned long long)snaps[i].maxN.Q,snaps[i].maxN.norm,snaps[i].maxN.pre,
   (unsigned long long)snaps[i].minN.n,(unsigned long long)snaps[i].minN.Q,snaps[i].minN.norm,snaps[i].minN.pre);
 }
 fprintf(f,"]\n}\n"); fclose(f);
 printf("N=%llu Q=%llu maxNorm=%.12Lf at %llu minNorm=%.12Lf at %llu pre=%d\n",(unsigned long long)N,(unsigned long long)Q,maxN.norm,(unsigned long long)maxN.n,minN.norm,(unsigned long long)minN.n,minN.pre);
 return 0;
}
