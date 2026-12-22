// one base round developed by a regular group of order 8; points 4*8 + infinity(32)
#include <bits/stdc++.h>
using namespace std; typedef uint64_t u64;
int mul[8][8],inv_[8];
struct B{u64 p,o;int s;};
u64 nodes=0,sols=0; vector<B> st_; 
int orb[33][33];
u64 lvl[10];
void out(){sols++; if(sols<=3){printf("SOL");for(auto&b:st_){printf(" [");for(int i=0;i<33;i++)if(b.p>>i&1)printf("%d ",i);printf("]");}puts("");fflush(stdout);}}
void rec(const vector<B>&c,u64 cov,int n4,int n5,int d){
  nodes++;lvl[d]++; if(!n4&&!n5){out();return;}
  int cnt[33]={0}; for(auto&b:c){u64 q=b.p;while(q){cnt[__builtin_ctzll(q)]++;q&=q-1;}}
  int bp=-1;for(int i=0;i<33;i++)if(!(cov>>i&1)&&(bp<0||cnt[i]<cnt[bp]))bp=i;
  if(!cnt[bp])return;
  vector<B> nc; nc.reserve(c.size()/2);
  for(auto&b:c)if(b.p>>bp&1){
    int a4=n4-(b.s==4),a5=n5-(b.s==5);
    nc.clear(); for(auto&x:c)if(!(x.p&b.p)&&!(x.o&b.o)&&(x.s==4?a4>0:a5>0))nc.push_back(x);
    st_.push_back(b);rec(nc,cov|b.p,a4,a5,d+1);st_.pop_back();
  }
}
int main(int c,char**v){int g=atoi(v[1]);
  if(g==0)for(int a=0;a<8;a++)for(int b=0;b<8;b++)mul[a][b]=(a+b)%8;
  else { // Q8: i^a j^b, a mod4,b mod2, j i = i^-1 j, j^2=i^2
    for(int x=0;x<8;x++)for(int y=0;y<8;y++){int a=x&3,b=x>>2,A=y&3,Bb=y>>2;int r=(a+(b?4-A:A))%4,s=b+Bb;if(s==2){r=(r+2)%4;s=0;}mul[x][y]=r|s<<2;}}
  memset(orb,-1,sizeof orb);int no=0;
  auto act=[&](int h,int x){return x==32?32:(x/8)*8+mul[h][x%8];};
  for(int x=0;x<33;x++)for(int y=x+1;y<33;y++)if(orb[x][y]==-1){set<pair<int,int>>S;for(int h=0;h<8;h++){int a=act(h,x),b=act(h,y);if(a>b)swap(a,b);S.insert({a,b});}
    int id=S.size()==8?no++:-2;for(auto&p:S)orb[p.first][p.second]=orb[p.second][p.first]=id;}
  fprintf(stderr,"regular pair orbits %d\n",no);
  vector<B> all;
  function<void(int,int,u64,u64)> gen=[&](int last,int s,u64 p,u64 o){ if(s>=4)all.push_back({p,o,s}); if(s==5)return;
    for(int x=last+1;x<33;x++){u64 oo=o;bool ok=true;for(int y=0;y<x&&ok;y++)if(p>>y&1){int k=orb[y][x];if(k<0||oo>>k&1)ok=false;else oo|=1ull<<k;}if(ok)gen(x,s+1,p|1ull<<x,oo);}};
  gen(-1,0,0,0); fprintf(stderr,"blocks %zu\n",all.size());
  u64 I=1ull<<32;
  for(u64 f:{I|1|1<<8|1<<16|1<<24, I|1|1<<8|1<<16}){
    for(auto&b:all)if(b.p==f){vector<B> nc;for(auto&x:all)if(!(x.p&b.p)&&!(x.o&b.o))nc.push_back(x);
      fprintf(stderr,"start %d cands %zu\n",b.s,nc.size());st_={b};
      rec(nc,b.p,2-(b.s==4),5-(b.s==5),1);
      fprintf(stderr,"done nodes %lu sols %lu\n",nodes,sols);for(int i=1;i<8;i++)fprintf(stderr,"L%d %lu ",i,lvl[i]);fprintf(stderr,"\n");}}
}
