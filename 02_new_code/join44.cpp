// NEW FILE (written for the reproducibility package; not used in the discovery).
// Independent exhaustive search for the case "automorphism of order 8 acting on the rounds as 4+4".
// Shares no code with ex.cpp and uses a different algorithm: enumerate ALL admissible base rounds A,
// ALL admissible base rounds B, then find all pairs (A,B) whose pair-orbit masks are disjoint.
//
// People 0..31 = (cycle x>>3, position x&7), 32 = infinity. s: position -> position+1 mod 8.
// s^4 is x -> x^4 (bitwise xor). Normal form (see MATHEMATICS.md, section 5):
//   round A contains {0,4,8,12,32}; round B contains {16,20,24,28,32};
//   the other groups come in swapped pairs {G, G^4}: two pairs of 5-groups, one pair of 4-groups.
#include <cstdio>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std; typedef uint64_t u64;
int id[32][32]; // regular pair-orbit number, -1 for {x,x^4}
struct Rnd{u64 mask; unsigned char g[3][5];}; // g[0],g[1]: 5-groups, g[2]: 4-group (last entry unused)
static void enumerate(const vector<int>&reps,u64 start,vector<Rnd>&out){
  // reps: 14 people, one from each s^4-orbit still to be placed
  Rnd cur; vector<char> used(14,0);
  struct F{ const vector<int>&R; vector<char>&U; Rnd&c; vector<Rnd>&o;
    void next(int n5,bool f4,u64 m){ int p=0; while(p<14&&U[p])p++; if(p==14){c.mask=m;o.push_back(c);return;}
      U[p]=1;
      if(n5<2){c.g[n5][0]=R[p];ext(c.g[n5],1,5,p,m,n5+1,f4);}
      if(!f4){c.g[2][0]=R[p];c.g[2][4]=255;ext(c.g[2],1,4,p,m,n5,true);}
      U[p]=0; }
    void ext(unsigned char*b,int k,int s,int last,u64 m,int n5,bool f4){ if(k==s){next(n5,f4,m);return;}
      for(int q=last+1;q<14;q++)if(!U[q])for(int e=0;e<8;e+=4){int x=R[q]^e;u64 mm=m;bool ok=true;
        for(int i=0;i<k&&ok;i++){int o=id[b[i]][x];if(o<0||(mm>>o&1))ok=false;else mm|=1ull<<o;}
        if(ok){U[q]=1;b[k]=x;ext(b,k+1,s,q,mm,n5,f4);U[q]=0;}}}
  } f{reps,used,cur,out}; f.next(0,false,start);
}
vector<Rnd> A,B; vector<pair<int,int>> sol;
// A and B use 30 regular orbits each out of 64, so at most 4 orbits stay unused ("waste").
void join(vector<int>&a,vector<int>&b,int bit,int waste){ if(a.empty()||b.empty()||waste>4)return;
  if(bit==64||a.size()*b.size()<64){for(int i:a)for(int j:b)if(!(A[i].mask&B[j].mask))sol.push_back({i,j});return;}
  vector<int>a0,a1,b0,b1;for(int i:a)(A[i].mask>>bit&1?a1:a0).push_back(i);for(int j:b)(B[j].mask>>bit&1?b1:b0).push_back(j);
  join(a1,b0,bit+1,waste);join(a0,b1,bit+1,waste);join(a0,b0,bit+1,waste+1);}
int main(int argc,char**argv){ int n=0; for(auto&r:id)for(int&x:r)x=-1;
  for(int x=0;x<32;x++)for(int y=0;y<32;y++)if(x!=y&&id[x][y]<0&&y!=(x^4)){for(int t=0;t<8;t++){int u=(x&24)|((x+t)&7),v=(y&24)|((y+t)&7);id[u][v]=id[v][u]=n;}n++;}
  // the 4 further regular orbits are {infinity, cycle i}: numbers 60..63
  printf("regular pair orbits not containing infinity: %d\n",n); if(n!=60)return 1;
  auto infmask=[&](int c,int d){return 1ull<<(60+c)|1ull<<(60+d)|1ull<<id[8*c][8*d]|1ull<<id[8*c][8*d+4];};
  vector<int> ra,rb; for(int x=0;x<32;x++)if(!(x&4)){if(x!=0&&x!=8)ra.push_back(x);if(x!=16&&x!=24)rb.push_back(x);}
  enumerate(ra,infmask(0,1),A);enumerate(rb,infmask(2,3),B);
  for(auto&r:A)if(__builtin_popcountll(r.mask)!=30)return 2;
  printf("admissible base rounds: A %zu, B %zu\n",A.size(),B.size());fflush(stdout);
  vector<int>a(A.size()),b(B.size());for(size_t i=0;i<a.size();i++)a[i]=i;for(size_t i=0;i<b.size();i++)b[i]=i;
  join(a,b,0,0); printf("normalised schedules: %zu\n",sol.size());
  FILE*f=fopen(argc>1?argv[1]:"join44_solutions.txt","w"); if(!f)return 3;
  for(auto&p:sol){for(int w=0;w<2;w++){Rnd&r=w?B[p.second]:A[p.first];int o=w?16:0;fprintf(f,"%d %d %d %d 32",o,o+4,o+8,o+12);
      for(int g=0;g<3;g++)for(int e=0;e<8;e+=4){fprintf(f," |");for(int k=0;k<(g<2?5:4);k++)fprintf(f," %d",r.g[g][k]^e);}
      fprintf(f,w?"\n":" ; ");}}
  fclose(f);}
