// orbit-level simulated annealing. modes: z4, q-free, z3 a-e, z2 f, none
#include <bits/stdc++.h>
using namespace std; typedef uint64_t u64;
static u64 S0,S1; static inline u64 rn(){u64 a=S0,b=S1;S0=b;a^=a<<23;S1=a^b^(a>>17)^(b>>26);return S1+b;}
static inline double ru(){return (rn()>>11)*0x1.0p-53;}
int V=33; vector<vector<int>> G; int R; int orb[33][33]; vector<int> olen; vector<int> pre;
vector<vector<vector<int>>> fixedRounds;
int main(int c,char**v){
  string m=v[1]; double T0=atof(v[2]),T1=atof(v[3]); u64 IT=(u64)atof(v[4]); int secs=atoi(v[5]); u64 seed=atoi(v[6]); S0=seed*0x9E3779B97F4A7C15ull+1;S1=seed^0xD1B54A32D192ED03ull;for(int i=0;i<20;i++)rn();
  vector<int> g(33); iota(g.begin(),g.end(),0); int ord=1;
  if(m=="z4"){ord=4;R=2;for(int i=0;i<32;i++)g[i]=i/4*4+(i+1)%4;}
  else if(m[0]=='z'&&m[1]=='2'){ord=2;R=4;int f=m[2]-'0';for(int i=0;i<33-f;i++)g[i]=i^1;}
  else if(m[0]=='z'&&m[1]=='3'){ord=3;R=2;for(int i=0;i<27;i++)g[i]=i/3*3+(i+1)%3;}
  else R=8;
  vector<int> h(33);iota(h.begin(),h.end(),0);for(int k=0;k<ord;k++){G.push_back(h);for(auto&x:h)x=g[x];}
  if(ord==3){ // fixed points f1..f6=27..32
    int S[5][6]={{1,2,3,5,4,6},{1,3,2,5,4,6},{3,4,1,5,2,6},{3,5,1,2,4,6},{3,5,1,4,2,6}}; int*q=S[m[2]-'a'];
    auto F=[&](int k){return 26+k;}; auto O=[&](int o,vector<int>e){vector<int>b{3*o,3*o+1,3*o+2};for(int x:e)b.push_back(x);return b;};
    vector<vector<int>>r1{O(0,{F(1)}),O(1,{F(2)}),O(2,{F(3),F(4)}),O(3,{F(5),F(6)})},r2{O(4,{F(q[0])}),O(5,{F(q[1])}),O(6,{F(q[2]),F(q[3])}),O(7,{F(q[4]),F(q[5])})};
    for(int s=0;s<3;s++){r1.push_back({12+s,15+s,18+s,21+s,24+s});r2.push_back({s,3+s,6+s,9+s,24+s});}
    fixedRounds={r1,r2};}
  memset(orb,-1,sizeof orb);
  for(int x=0;x<33;x++)for(int y=x+1;y<33;y++)if(orb[x][y]<0){set<pair<int,int>>s;for(auto&p:G){int a=p[x],b=p[y];if(a>b)swap(a,b);s.insert({a,b});}
    for(auto&p:s)orb[p.first][p.second]=orb[p.second][p.first]=olen.size(); olen.push_back(s.size());}
  int N=olen.size(); pre.assign(N,0); for(int i=0;i<N;i++)if(olen[i]<ord)pre[i]=1;
  for(auto&r:fixedRounds)for(auto&b:r)for(int x:b)for(int y:b)if(x<y)pre[orb[x][y]]=1;
  int avail=0;for(int i=0;i<N;i++)avail+=!pre[i];
  fprintf(stderr,"%s ord %d base rounds %d avail orbits %d need %d\n",m.c_str(),ord,R,avail,62*R);
  auto t0=chrono::steady_clock::now(); int gbest=1e9; map<int,int> hist; int runs=0;
  vector<array<int,33>> grp(R),pos(R); vector<array<array<int,5>,7>> mem(R); int sz[7]={5,5,5,5,5,4,4};
  while(chrono::duration<double>(chrono::steady_clock::now()-t0).count()<secs){
    vector<int> cnt=pre;
    for(int r=0;r<R;r++){int p[33];for(int i=0;i<33;i++)p[i]=i;for(int i=32;i>0;i--)swap(p[i],p[rn()%(i+1)]);int k=0;for(int b=0;b<7;b++)for(int j=0;j<sz[b];j++){mem[r][b][j]=p[k];grp[r][p[k]]=b;pos[r][p[k]]=j;k++;}
      for(int b=0;b<7;b++)for(int i=0;i<sz[b];i++)for(int j=0;j<i;j++)cnt[orb[mem[r][b][i]][mem[r][b][j]]]++;}
    int E=0; for(int x:cnt)E+=x>1?x-1:0;
    int best=E; double T=T0,al=pow(T1/T0,1.0/(IT/1000));
    for(u64 it=0;it<IT&&E;it++){ if(it%1000==999)T*=al;
      u64 q=rn(); int r=(q&0xffff)*R>>16; q>>=16; int x=(q&0xffff)*33>>16; q>>=16;int y=(q&0xffff)*33>>16;
      int a=grp[r][x],b=grp[r][y]; if(a==b)continue;
      int d=0; auto&A=mem[r][a];auto&B=mem[r][b]; int*ox=orb[x],*oy=orb[y];
      for(int i=0;i<sz[a];i++)if(A[i]!=x)d-=(--cnt[ox[A[i]]])>=1;
      for(int i=0;i<sz[b];i++)if(B[i]!=y)d-=(--cnt[oy[B[i]]])>=1;
      for(int i=0;i<sz[a];i++)if(A[i]!=x)d+=(cnt[oy[A[i]]]++)>=1;
      for(int i=0;i<sz[b];i++)if(B[i]!=y)d+=(cnt[ox[B[i]]]++)>=1;
      if(d<=0||ru()<exp(-d/T)){E+=d; A[pos[r][x]]=y;B[pos[r][y]]=x;swap(pos[r][x],pos[r][y]);grp[r][x]=b;grp[r][y]=a;if(E<best)best=E;}
      else { for(int i=0;i<sz[a];i++)if(A[i]!=x){cnt[oy[A[i]]]--;cnt[ox[A[i]]]++;} for(int i=0;i<sz[b];i++)if(B[i]!=y){cnt[ox[B[i]]]--;cnt[oy[B[i]]]++;}}
    }
    hist[best]++;runs++; if(best<gbest){gbest=best;fprintf(stderr,"%s run %d best %d t=%.0f\n",m.c_str(),runs,best,chrono::duration<double>(chrono::steady_clock::now()-t0).count());}
    if(!E){ printf("SOLUTION %s\n",m.c_str());
      for(auto&r:fixedRounds){for(auto&b:r){for(int x:b)printf("%d ",x);printf("| ");}puts("");}
      for(int r=0;r<R;r++)for(auto&p:G){for(int b=0;b<7;b++){for(int j=0;j<sz[b];j++)printf("%d ",p[mem[r][b][j]]);printf("| ");}puts("");}
      fflush(stdout); return 0;}
  }
  fprintf(stderr,"%s hist:",m.c_str());for(auto&p:hist)fprintf(stderr," %d:%d",p.first,p.second);fprintf(stderr,"\n");
}
