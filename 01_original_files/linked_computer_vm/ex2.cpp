// exact search: usage ex file timelimit ; file: n, then per instance: name |G|, |G| lines of 33 point images + 8 round images
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <array>
#include <map>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <numeric>
#include <functional>
#include <random>
#include <chrono>
#include <iostream>
#include <fstream>
using namespace std; typedef uint64_t u64; typedef unsigned __int128 u128;
struct O3{u64 a[3];};
struct C{u64 p; O3 o; int r,n4,n5; u64 b;};
typedef array<signed char,41> Perm; // 33 points + 8 rounds
int NG; vector<Perm> G,Gi; int orb[33][33]; vector<int> olen; int NO;
int rrep[8],rel[8]; // round -> rep index, element mapping rep to it
vector<int> reps; vector<vector<int>> H; vector<C> all; vector<unordered_map<u64,int>> idx;
u64 nodes,limit_; double tl; chrono::steady_clock::time_point t0; bool tout; u64 lv[64]; int maxd; mt19937_64 rng(1);
struct S{int r;u64 b;}; vector<S> st_; u64 nsol; string name;
u64 ap(const Perm&g,u64 m){u64 r=0;while(m){r|=1ull<<g[__builtin_ctzll(m)];m&=m-1;}return r;}
u64 canon(int ri,u64 b){u64 m=~0ull;for(int h:H[ri])m=min(m,ap(G[h],b));return m;}
Perm mulp(const Perm&a,const Perm&b){Perm c;for(int i=0;i<33;i++)c[i]=a[b[i]];for(int i=33;i<41;i++)c[i]=a[b[i]];return c;}
Perm invp(const Perm&a){Perm c;for(int i=0;i<41;i++)c[a[i]]=i;return c;}
int act(const Perm&g,int ci){const C&c=all[ci];int r=g[33+reps[c.r]]-33;int rr=rrep[r];u64 b=ap(Gi[rel[r]],ap(g,c.b));auto it=idx[rr].find(canon(rr,b));return it==idx[rr].end()?-1:it->second;}
int slackmax=32;
void sol(){nsol++;printf("SOLUTION %s\n",name.c_str());vector<vector<u64>> R(8);
  for(auto&s:st_)for(int g=0;g<NG;g++){int r=G[g][33+reps[s.r]]-33;u64 b=ap(G[g],s.b);if(find(R[r].begin(),R[r].end(),b)==R[r].end())R[r].push_back(b);}
  for(auto&r:R){for(u64 b:r){for(int i=0;i<33;i++)if(b>>i&1)printf("%d ",i);printf("| ");}puts("");}fflush(stdout);}
int n4[8],n5[8]; u64 cov[8];
void rec(vector<int>&c,O3 used,int d,vector<Perm>&gens,bool sym){
  nodes++;lv[d]++;maxd=max(maxd,d);
  if((nodes&255)==0&&chrono::duration<double>(chrono::steady_clock::now()-t0).count()>tl){tout=true;return;}
  int nr=reps.size(); static thread_local int cnt[8][33]; memset(cnt,0,sizeof cnt); O3 un=used;
  for(int i:c){const C&x=all[i];un.a[0]|=x.o.a[0];un.a[1]|=x.o.a[1];un.a[2]|=x.o.a[2];u64 q=x.p;int*k=cnt[x.r];while(q){k[__builtin_ctzll(q)]++;q&=q-1;}}
  int tot=0;for(int w=0;w<3;w++){u64 q=un.a[w];while(q){tot+=olen[w*64+__builtin_ctzll(q)];q&=q-1;}} if(tot<496)return;
  int br=-1,bp=0,bc=1<<30;bool any=false;
  for(int r=0;r<nr;r++)for(int p=0;p<33;p++)if(!(cov[r]>>p&1)){any=true;if(cnt[r][p]<bc){bc=cnt[r][p];br=r;bp=p;}}
  if(!any){sol();return;} if(!bc)return;
  vector<int> br_; for(int i:c)if(all[i].r==br&&(all[i].p>>bp&1))br_.push_back(i);
  vector<char> dead; bool use=sym&&!gens.empty()&&c.size()>200; if(use)dead.assign(all.size(),0);
  vector<int> nc;
  for(int i:br_){ if(tout)return; vector<Perm> ng;
    if(use){ if(dead[i])continue; // orbit of i
      unordered_map<int,int> pos;vector<int> q{i};vector<Perm> tr;Perm id;iota(id.begin(),id.end(),0);tr.push_back(id);pos[i]=0;
      bool keep=true;
      for(size_t k=0;k<q.size();k++)for(auto&g:gens){int j=act(g,q[k]);if(j<0){fprintf(stderr,"bad act\n");exit(1);}if(!pos.count(j)){pos[j]=q.size();q.push_back(j);tr.push_back(mulp(g,tr[k]));}}
      for(int j:q)dead[j]=1; dead[i]=2;
      set<Perm> gs; // random schreier generators
      Perm w=id; for(int t=0;t<400&&gs.size()<12;t++){ w=mulp(gens[rng()%gens.size()],w); int j=act(w,i); Perm s=mulp(invp(tr[pos[j]]),w); if(s!=id)gs.insert(s);} ng.assign(gs.begin(),gs.end()); }
    const C&b=all[i]; int r=b.r; if(n4[r]<b.n4||n5[r]<b.n5){if(use)dead[i]=1;continue;}
    n4[r]-=b.n4;n5[r]-=b.n5;cov[r]|=b.p; O3 u=used;for(int w=0;w<3;w++)u.a[w]|=b.o.a[w];
    nc.clear(); for(int j:c){const C&x=all[j]; if(use&&dead[j]==1&&true){ /* same orbit as current rep must stay available (not yet deleted) */ }
      if((x.o.a[0]&b.o.a[0])|(x.o.a[1]&b.o.a[1])|(x.o.a[2]&b.o.a[2]))continue; if(x.r==r&&((x.p&b.p)||x.n4>n4[r]||x.n5>n5[r]))continue; if(use&&dead[j]==3)continue; nc.push_back(j);}
    st_.push_back({b.r,b.b}); rec(nc,u,d+1,ng,use); st_.pop_back();
    n4[r]+=b.n4;n5[r]+=b.n5;cov[r]&=~b.p;
    if(use)for(size_t k=0;k<dead.size();k++)if(dead[k])dead[k]=3; // delete whole orbit
    if(!use){/* no deletion needed: exact cover on item */}
  }
}
int main(int ac,char**av){ifstream f(av[1]);tl=atof(av[2]);int part=ac>3?atoi(av[3]):0,parts=ac>4?atoi(av[4]):1;int n;f>>n;
 for(int t=0;t<n;t++){f>>name>>NG;G.assign(NG,Perm());for(auto&g:G)for(int i=0;i<41;i++){int x;f>>x;g[i]=i<33?x:33+x;}
  if(t%parts!=part)continue;
  t0=chrono::steady_clock::now();Gi.clear();for(auto&g:G)Gi.push_back(invp(g));
  memset(orb,-1,sizeof orb);olen.clear();
  for(int x=0;x<33;x++)for(int y=x+1;y<33;y++)if(orb[x][y]<0){set<pair<int,int>>s;for(auto&g:G){int a=g[x],b=g[y];if(a>b)swap(a,b);s.insert({a,b});}for(auto&p:s)orb[p.first][p.second]=orb[p.second][p.first]=olen.size();olen.push_back(s.size());}
  NO=olen.size(); if(NO>192){printf("%s TOOMANY %d\n",name.c_str(),NO);continue;}
  reps.clear();H.clear();for(int r=0;r<8;r++)rrep[r]=-1;
  for(int r=0;r<8;r++)if(rrep[r]<0){vector<int>h;for(int g=0;g<NG;g++){int s=G[g][33+r]-33;if(s==r)h.push_back(g);if(rrep[s]<0){rrep[s]=reps.size();rel[s]=g;}}reps.push_back(r);H.push_back(h);}
  all.clear();idx.assign(reps.size(),{});
  for(size_t ri=0;ri<reps.size();ri++){auto&h=H[ri];
    vector<int> cnt(NO,0);
    function<void(int,int,u64)> gen=[&](int last,int s,u64 b){
      if(s>=4){ int stab=0;bool ok=true;u64 un=0;for(int g:h){u64 q=ap(G[g],b);if(q==b)stab++;else if(q&b){ok=false;break;}un|=q;}
        if(ok&&canon(ri,b)==b){C c;c.p=un;c.r=ri;c.b=b;c.o={{0,0,0}};int k=h.size()/stab;c.n4=s==4?k:0;c.n5=s==5?k:0; if(c.n4>2||c.n5>5)ok=false;
          int pts[5],m=0;u64 q=b;while(q){pts[m++]=__builtin_ctzll(q);q&=q-1;}
          int o[10],l=0;for(int i=0;i<m;i++)for(int j=0;j<i;j++)o[l++]=orb[pts[i]][pts[j]];
          for(int i=0;i<l&&ok;i++){int e=0;for(int j=0;j<l;j++)e+=o[j]==o[i];if(e*NG/stab>olen[o[i]])ok=false;c.o.a[o[i]>>6]|=1ull<<(o[i]&63);}
          if(ok){idx[ri][b]=all.size();all.push_back(c);}}}
      if(s==5)return; for(int x=last+1;x<33;x++)gen(x,s+1,b|1ull<<x);};
    gen(-1,0,0);}
  // centralizer generators
  vector<Perm> gens;Perm id;iota(id.begin(),id.end(),0);
  auto same=[&](int x,int y){for(auto&g:G)if((g[x]==x)!=(g[y]==y))return false;return true;};
  for(int part2=0;part2<2;part2++){int lo=part2?33:0,hi=part2?41:33;vector<char>done(41,0);vector<int> base;for(int x=lo;x<hi;x++)if(!done[x]){base.push_back(x);for(auto&g:G)done[g[x]]=1;}
    for(size_t bi=0;bi<base.size();bi++){int x=base[bi];vector<char> inorb(41,0);for(auto&g:G)inorb[g[x]]=1;
      for(int y=lo;y<hi;y++)if(y!=x&&inorb[y]&&same(x,y)){Perm s=id;for(auto&g:G)s[g[x]]=g[y];gens.push_back(s);}
      bool did=false;for(size_t bj=bi+1;bj<base.size()&&!did;bj++){int z=base[bj];for(auto&g:G)if(same(x,g[z])){int y=g[z];Perm s=id;for(auto&q:G){s[q[x]]=q[y];s[q[y]]=q[x];}gens.push_back(s);did=true;break;}}}}
  vector<int> c(all.size());iota(c.begin(),c.end(),0);for(int i=0;i<8;i++){n4[i]=2;n5[i]=5;cov[i]=0;}
  nodes=nsol=0;tout=false;maxd=0;memset(lv,0,sizeof lv);st_.clear();
  rec(c,O3{{0,0,0}},0,gens,true);
  printf("%s %s sols %lu nodes %lu maxd %d cands %zu rorb %zu time %.1f\n",name.c_str(),tout?"TIMEOUT":"DONE",nsol,nodes,maxd,all.size(),reps.size(),chrono::duration<double>(chrono::steady_clock::now()-t0).count());fflush(stdout);
 }}
