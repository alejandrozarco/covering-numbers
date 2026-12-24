// independent referee code. Parameter K: v=2K points, 15 blocks of size K, all triples.
// others n=2K-2. T blocks have K-2 others, X/Y blocks K-1 others, Z blocks K others.
#include <vector>
#include <array>
#include <set>
#include <map>
#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <functional>
#include <cassert>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <sys/resource.h>
#include <unistd.h>
using namespace std; typedef unsigned long long u64; typedef vector<int> V;
int K,n,E; const int ORD[7]={1,2,4,6,5,3,7};
#define pc __builtin_popcount
int tm_[16],cls[16]; int csz[7],cst[8];
int pmask[24][16];
void perms(){int p[4]={0,1,2,3},i=0;do{for(int m=0;m<16;m++){int r=0;for(int b=0;b<4;b++)if(m>>b&1)r|=1<<p[b];pmask[i][m]=r;}i++;}while(next_permutation(p,p+4));}
void setprof(array<int,4>P){int q=P[0],d1=P[1],d2=P[2],d3=P[3];int s=K-2-E+q; int z[7]={s+d1,s+d2,s+d3,d1,d2,d3,q};int c=0;
 for(int i=0;i<7;i++){csz[i]=z[i];cst[i]=c;for(int j=0;j<z[i];j++){tm_[c]=ORD[i];cls[c]=i;c++;}}cst[7]=c;assert(c==n);}
set<V> recs; V cur; int cnt[4]; long rawseq;
V canon(const V&a){V best;for(int p=0;p<24;p++){V b(n);for(int i=0;i<n;i++)b[i]=pmask[p][a[i]];for(int c=0;c<7;c++)sort(b.begin()+cst[c],b.begin()+cst[c+1]);if(best.empty()||b<best)best=b;}return best;}
void gen(int i){ if(i==n){for(int b=0;b<4;b++)if(cnt[b]!=K-1)return;rawseq++;recs.insert(canon(cur));return;}
 int lo=(i>cst[cls[i]])?cur[i-1]:0;
 for(int m=lo;m<16;m++){ if(pc(m)+pc(tm_[i])<3)continue; bool ok=true;
  for(int b=0;b<4;b++)if((m>>b&1)&&cnt[b]==K-1)ok=false; if(!ok)continue;
  for(int j=0;j<i&&ok;j++)if(!(tm_[i]&tm_[j])&&!(m&cur[j]))ok=false; if(!ok)continue;
  for(int b=0;b<4;b++)if(cnt[b]+(m>>b&1)+(n-1-i)<K-1)ok=false; if(!ok)continue;
  cur[i]=m;for(int b=0;b<4;b++)cnt[b]+=m>>b&1; gen(i+1); for(int b=0;b<4;b++)cnt[b]-=m>>b&1;}}
// profile of (x,u) from x-side: masks 7 bits: T|X<<3; y has mask 7
array<int,4> prof(const V&s,int u){int U=tm_[u]|s[u]<<3;int bl[3],c=0;for(int b=0;b<7;b++)if(U>>b&1)bl[c++]=b;
 int q=0,d[3]={0,0,0};auto add=[&](int M){int k=0,miss=0;for(int i=0;i<3;i++){if(M>>bl[i]&1)k++;else miss=i;}assert(k>0);if(k==3)q++;else if(k==2)d[miss]++;};
 for(int w=0;w<n;w++)if(w!=u)add(tm_[w]|s[w]<<3); add(7); sort(d,d+3,greater<int>());return {q,d[0],d[1],d[2]};}
array<int,4> P;
int hmask(const V&s){int H=0;for(int u=0;u<n;u++)if(pc(tm_[u])+pc(s[u])==3){auto p=prof(s,u);assert(2*p[0]+p[1]+p[2]+p[3]==E);if(p<P)H|=1<<u;}return H;}
u64 raw,aligned,searched,nodes,sols; int trT[600];int ntr; unsigned trm[600];
int need[16]; u64 maxmiss; ofstream solout; bool usehigh=true; u64 nodecap=0;
V Xa,Ya; int XB[4],YB[4],TB[3];
set<vector<int>> *solset=nullptr;
void emit(int*B){ // pad to exactly K in every way
 function<void(int)> f=[&](int j){ if(j==4){ sols++; if(solout.is_open()&&sols<=20000000){ for(int i=0;i<3;i++)solout<<(TB[i]|3<<n)<<' ';for(int i=0;i<4;i++)solout<<(XB[i]|1<<n)<<' ';for(int i=0;i<4;i++)solout<<(YB[i]|2<<n)<<' ';for(int i=0;i<4;i++)solout<<B[i]<<(i<3?' ':'\n');}return;}
  int s=pc(B[j]);if(s==K){f(j+1);return;} int sv=B[j];for(int M=0;M<(1<<n);M++)if(pc(M)==K&&(M&sv)==sv){B[j]=M;f(j+1);}B[j]=sv;};
 f(0);}
bool stopfirst=false;
int C3[17];
void rec(int*B,const unsigned short*L,int m){ nodes++;
 unsigned short N[600];int nb;int best,bs,bf;
 // propagate
 while(true){ nb=0;best=9;bs=-1;bf=0;bool ch=false;
  for(int i=0;i<m;i++){unsigned t=L[i];int f=0,c=0;bool cov=false;for(int j=0;j<4;j++){int un=B[j]|t;if(un==B[j]){cov=true;break;}if(pc(un)<=K){f|=1<<j;c++;}}
   if(cov)continue; if(!c)return; if(c==1){int j=__builtin_ctz(f);B[j]|=t;ch=true;continue;} N[nb++]=t; if(c<best||(c==best&&0)){best=c;bs=t;bf=f;}}
  if(!ch)break; L=N; m=nb; // N reused in place: writes trail reads
 }
 if(nb==0){emit(B);return;}
 int cap=0,cv=0;for(int j=0;j<4;j++){int s=pc(B[j]);cap+=K-s;cv+=C3[K]-C3[s];} if(cv<nb)return;
 for(int u=0;u<n;u++){int c=0,av=0;for(int j=0;j<4;j++){int in=B[j]>>u&1;c+=in;if(!in&&pc(B[j])<K)av++;}int g=need[u]-c;if(g>0){if(g>av)return;cap-=g;}} if(cap<0)return;
 for(int j=0;j<4;j++)if(bf>>j&1){bool dup=false;for(int i=0;i<j;i++)if(B[i]==B[j])dup=true;if(dup)continue;int BB[4]={B[0],B[1],B[2],B[3]};BB[j]|=bs;rec(BB,N,nb);}
}

typedef unsigned short US; static US sup[5][65536], meet_[16][65536]; US hasbit[4], szle[9]; int minpc[65536], uni[65536], inter[65536];
void tables(){for(int j=0;j<4;j++){hasbit[j]=0;for(int m=0;m<16;m++)if(m>>j&1)hasbit[j]|=1<<m;}for(int s=0;s<9;s++){szle[s]=0;for(int m=0;m<16;m++)if(pc(m)<=s)szle[s]|=1<<m;}
 static US s1[5][16],m1[16][16];for(int m=0;m<16;m++){for(int a=0;a<5;a++){s1[a][m]=0;for(int k=0;k<16;k++)if(pc(m&k)>=a)s1[a][m]|=1<<k;}for(int U=0;U<16;U++){m1[U][m]=0;for(int k=0;k<16;k++)if(m&k&U)m1[U][m]|=1<<k;}}
 minpc[0]=99;uni[0]=0;inter[0]=15;for(int D=1;D<65536;D++){int l=__builtin_ctz(D),r=D&(D-1);minpc[D]=min(minpc[r],pc(l));uni[D]=uni[r]|l;inter[D]=inter[r]&l;for(int a=0;a<5;a++)sup[a][D]=sup[a][r]|s1[a][l];for(int U=0;U<16;U++)meet_[U][D]=meet_[U][r]|m1[U][l];}}
struct Tr{unsigned char a,b,c;}; Tr TR[600]; int nTR; struct Pr{unsigned char a,b,k;}; Pr PR[200]; int nPR; int actdeg[16];
bool prop(US*D){ while(true){ US O[16];memcpy(O,D,32);
  int tot=0;int mn[16];for(int u=0;u<n;u++){if(!D[u])return false;mn[u]=minpc[D[u]];tot+=mn[u];} int sl=4*K-tot;if(sl<0)return false;
  for(int u=0;u<n;u++)if(mn[u]+sl<4)D[u]&=szle[mn[u]+sl];
  for(int j=0;j<4;j++){int f=0,p=0;for(int u=0;u<n;u++){f+=inter[D[u]]>>j&1;p+=uni[D[u]]>>j&1;}if(f>K||p<K)return false;if(f==K&&p>K){for(int u=0;u<n;u++)if(!(inter[D[u]]>>j&1))D[u]&=~hasbit[j];}else if(p==K&&f<K){for(int u=0;u<n;u++)if(uni[D[u]]>>j&1)D[u]&=hasbit[j];}}
  for(int i=0;i<nPR;i++){auto&p=PR[i];D[p.b]&=sup[p.k][D[p.a]];D[p.a]&=sup[p.k][D[p.b]];}
  for(int i=0;i<nTR;i++){auto&t=TR[i];int ua=uni[D[t.a]],ub=uni[D[t.b]];US&A=D[t.a],&B=D[t.b],&C=D[t.c];C&=meet_[ua][B];B&=meet_[ua][C];A&=meet_[ub][C];C&=meet_[ub][A];int uc=uni[C];A&=meet_[uc][B];B&=meet_[uc][A];if(!A||!B||!C)return false;}
  if(!memcmp(O,D,32))return true; }}
void rec2(const US*D0){ nodes++; US D[16];memcpy(D,D0,32); if(!prop(D))return;
 int b=-1,bs=99;for(int u=0;u<n;u++){int c=pc(D[u]);if(c>1&&(c<bs||(c==bs&&actdeg[u]>actdeg[b]))){bs=c;b=u;}}
 if(b<0){ int B[4]={0,0,0,0};for(int u=0;u<n;u++){int m=__builtin_ctz(D[u]);for(int j=0;j<4;j++)B[j]|=(m>>j&1)<<u;}
  for(int j=0;j<4;j++)if(pc(B[j])!=K)return; for(int i=0;i<nTR;i++){unsigned t=1u<<TR[i].a|1u<<TR[i].b|1u<<TR[i].c;bool c=false;for(int j=0;j<4;j++)c|=(B[j]&t)==t;if(!c)return;} emit(B);return;}
 int hist[4];for(int j=0;j<4;j++){hist[j]=0;for(int u=0;u<n;u++)if(!(D[u]&(D[u]-1)))hist[j]|=(__builtin_ctz(D[u])>>j&1)<<u;}
 // labels with equal history are interchangeable (propagation is label-symmetric): 1-bits first
 for(int m=15;m>=0;m--)if(D[b]>>m&1){bool ok=true;for(int i=0;i<4&&ok;i++)for(int j=i+1;j<4;j++)if(hist[i]==hist[j]&&!(m>>i&1)&&(m>>j&1)){ok=false;break;}if(!ok)continue;US S[16];memcpy(S,D,32);S[b]=1<<m;rec2(S);}}
int engine=2;

static bool two(const int*nb,int all,int s,int from,int k,int bl){ // extend S; bl = S and its neighbours; need s vertices outside bl
 if(pc(all&~bl)<s)return false; if(k==s)return true; for(int i=from;i<n;i++)if(all>>i&1)if(two(nb,all,s,i+1,k+1,bl|nb[i]|1<<i))return true; return false;}
void leaf(int H){ aligned++;
 for(int j=0;j<4;j++){XB[j]=YB[j]=0;for(int i=0;i<n;i++){XB[j]|=(Xa[i]>>j&1)<<i;YB[j]|=(Ya[i]>>j&1)<<i;}}
 int A[11];for(int j=0;j<3;j++)A[j]=TB[j];for(int j=0;j<4;j++){A[3+j]=XB[j];A[7+j]=YB[j];}
 int fm[16];for(int i=0;i<n;i++)fm[i]=tm_[i]|Xa[i]<<3|Ya[i]<<7;
 // fast: covered neighbours by bitmask
 int blk[11];for(int j=0;j<11;j++)blk[j]=A[j];
 int act[16]={0},hh=0,cv_[16][16];int a[16][16];for(int i=0;i<n;i++)a[i][i]=0;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){int f=fm[i]&fm[j],c=0,b=0;for(int x=f;x;x&=x-1){c|=blk[__builtin_ctz(x)];b++;}int ms=((1<<n)-1)&~c&~(1<<i)&~(1<<j);if(b==0)ms=((1<<n)-1)&~(1<<i)&~(1<<j);cv_[i][j]=cv_[j][i]=ms;int h=pc(ms);hh+=h;if(h){act[i]|=1<<j;act[j]|=1<<i;}a[i][j]=a[j][i]=max(max(0,3-b),(h+K-3)/(K-2));}
 int m=hh/3; if(m>4*C3[K])return; int tot=0;
 for(int u=0;u<n;u++){int bd=7+(usehigh?(H>>u&1):0);int z=max(0,bd-pc(fm[u]));int s=0;for(int v=0;v<n;v++){z=max(z,a[u][v]);s+=a[u][v];}z=max(z,(s+K-2)/(K-1));z=max(z,(pc(act[u])+K-2)/(K-1));if(z>4)return;need[u]=z;tot+=z;}
 if(tot>4*K)return;
 if(engine>=2){ int (*lk)[16]=cv_;
  for(int u=0;u<n;u++)if(need[u]==2){int M=pc(act[u]);if(M>K-1&&!two(lk[u],act[u],M-(K-1),0,0,0)){need[u]=3;if(++tot>4*K)return;}}}
 searched++; unsigned short L[600];m=0;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int x=cv_[i][j]>>(j+1)<<(j+1);x;x&=x-1)L[m++]=1<<i|1<<j|(x&-x);
 if(engine==1){int B[4]={0,0,0,0};rec(B,L,m);return;}
 nTR=nPR=0;for(int i=0;i<m;i++){int t=L[i];int A=__builtin_ctz(t);t&=t-1;int Bb=__builtin_ctz(t);t&=t-1;TR[nTR++]={(unsigned char)A,(unsigned char)Bb,(unsigned char)__builtin_ctz(t)};}
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(a[i][j])PR[nPR++]={(unsigned char)i,(unsigned char)j,(unsigned char)a[i][j]};
 US D[16]={0};for(int u=0;u<n;u++){actdeg[u]=pc(act[u]);D[u]=0;for(int M=0;M<16;M++)if(pc(M)>=need[u])D[u]|=1<<M;}rec2(D);}
int HA; V Bs,Bh; // B record, and per position high flags
int bcount[7][16][2];
double budget=1e18; bool timedout=false; clock_t t0;
void align(int i,int H,int surplus){ if(timedout)return; if(i==n){leaf(H);if((aligned&255)==0&&double(clock()-t0)/CLOCKS_PER_SEC>budget)timedout=true;return;}
 int c=cls[i];int lo=(i>cst[c]&&Xa[i]==Xa[i-1])?Ya[i-1]:0;
 for(int m=lo;m<16;m++){ // high flag from y is a function of (class,mask): same mask same flag
  for(int g=0;g<2;g++)if(bcount[c][m][g]){ int hh=(HA>>i&1)|g; int base=pc(tm_[i])+pc(Xa[i])+pc(m); int s=surplus+max(usehigh?hh:0,base-7); if(s>K)continue; bcount[c][m][g]--;Ya[i]=m;align(i+1,H|hh<<i,s);bcount[c][m][g]++;}}}
int main(int argc,char**argv){ setpriority(PRIO_PROCESS,0,19); K=atoi(argv[1]);n=2*K-2;E=3*(K-2)-n;string mode=argv[2];perms();tables();if(argc>7)engine=atoi(argv[7]);for(int s=0;s<17;s++)C3[s]=s*(s-1)*(s-2)/6;
 string only=argc>3?argv[3]:"all"; if(argc>4&&string(argv[4])!="-")solout.open(argv[4]); if(argc>5)budget=atof(argv[5]); if(argc>6)usehigh=atoi(argv[6]);
 long total=0; ofstream rf; if(mode=="recs")rf.open(string(argv[4])+".recs");
 for(int q=0;2*q<=E;q++)for(int d1=E;d1>=0;d1--)for(int d2=d1;d2>=0;d2--){int d3=E-2*q-d1-d2;if(d3<0||d3>d2)continue;P={q,d1,d2,d3};string nm=to_string(q)+to_string(d1)+to_string(d2)+to_string(d3);
  if(only!="all"&&only!=nm)continue; setprof(P);recs.clear();cur.assign(n,0);memset(cnt,0,sizeof cnt);rawseq=0;gen(0);total+=recs.size();
  vector<V> R(recs.begin(),recs.end());vector<int>Hs;int okh=0;for(auto&r:R){Hs.push_back(hmask(r));okh+=pc(Hs.back())<=K;}
  printf("%s recs %zu raw %ld with<=K high %d",nm.c_str(),R.size(),rawseq,okh);fflush(stdout);
  if(mode=="recs"){for(auto&r:R){for(int i=0;i<n;i++)rf<<(tm_[i]|r[i]<<3)<<' ';rf<<"7\n";}puts("");continue;}
  for(int j=0;j<3;j++){TB[j]=0;for(int i=0;i<n;i++)TB[j]|=(tm_[i]>>j&1)<<i;}
  aligned=searched=nodes=sols=0;t0=clock();timedout=false;Ya.assign(n,0);
  size_t ia=0;const int WK=atoi(getenv("WK")),WN=atoi(getenv("WN"));string LG=string(getenv("LOGDIR"))+"/"+nm+"_"+to_string(WK)+"of"+to_string(WN)+".log";set<size_t> done;{ifstream f(LG);string l;while(getline(f,l)){size_t a;char e[8]={0};if(sscanf(l.c_str(),"rec %zu %*[^E]E%3s",&a,e)==2&&!strcmp(e,"ND"))done.insert(a);}}FILE*lf=fopen(LG.c_str(),"a");for(ia=0;ia<R.size();ia++){if((int)(ia%WN)!=WK||done.count(ia))continue;double la[1];while(getloadavg(la,1)==1&&la[0]>=8)sleep(60);u64 a0=aligned,s0=searched,n0=nodes,z0=sols;clock_t c0=clock();struct Fin{function<void()>f;~Fin(){f();}}fin{[&]{fprintf(lf,"rec %zu aligned %llu searched %llu nodes %llu sols %llu cpu %.1f END\n",ia,aligned-a0,searched-s0,nodes-n0,sols-z0,double(clock()-c0)/CLOCKS_PER_SEC);fflush(lf);}};Xa=R[ia];HA=Hs[ia];if(usehigh&&pc(HA)>K)continue;for(size_t ib=ia;ib<R.size()&&!timedout;ib++){ if(usehigh&&pc(Hs[ib])>K)continue;
    memset(bcount,0,sizeof bcount);for(int i=0;i<n;i++)bcount[cls[i]][R[ib][i]][Hs[ib]>>i&1]++;
    align(0,0,0);}}
  printf(" aligned %llu searched %llu nodes %llu sols %llu %s cpu %.1f\n",aligned,searched,nodes,sols,timedout?("TIMEOUT at record "+to_string(ia)).c_str():"COMPLETE",double(clock()-t0)/CLOCKS_PER_SEC);fflush(stdout);}
 printf("total recs %ld\n",total);}
