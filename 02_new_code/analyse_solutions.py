"""NEW FILE. usage: analyse_solutions.py LOG_WITH_16 JOIN44_SOLUTIONS PUBLISHED_CSV OUTDIR
Checks all schedules, decides which are equivalent under relabelling, and writes the solution files."""
import sys,re,csv,json,os
from collections import Counter
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from isomorphism import *
log,join,pub,out=sys.argv[1:5]
par=lambda l:[[int(x) for x in g.split()] for g in l.split('|') if g.strip()]
S=[[par(l) for l in b.strip().split('\n')] for b in re.findall(r'SOLUTION Z8:r0\.2\.0\.0:p4\.0\.0\.1\n((?:.*\|.*\n){8})',open(log).read())]
P=[[[int(x)-1 for x in c.split()] for c in r[1:]] for r in list(csv.reader(open(pub,encoding='utf-8-sig')))[1:]]
print('schedules in log:',len(S),'| all valid:',all(map(valid,S)),'| distinct as labelled schedules:',len({key(s) for s in S}))
print('published schedule valid:',valid(P),'| it is solution number',[i+1 for i,s in enumerate(S) if key(s)==key(P)])
maps=[isos(s,P,True) for s in S]
print('solutions isomorphic to the published one:',sum(map(bool,maps)),'of',len(S))
for f,s in zip(maps,S): assert key(apply(f[0],s))==key(P)
pairs=sum(bool(isos(S[i],S[j],True)) for i in range(len(S)) for j in range(i)); print('isomorphic pairs among them:',pairs,'of',len(S)*(len(S)-1)//2)
# ---- automorphism group
Au=isos(P,P); I=tuple(range(33)); mul=lambda a,b:tuple(a[b[i]] for i in range(33))
def order(f):
    k,g=1,f
    while g!=I: g=mul(f,g);k+=1
    return k
print('automorphism group of the schedule: order',len(Au),'| element orders',dict(sorted(Counter(map(order,Au)).items())),'| abelian',all(mul(a,b)==mul(b,a) for a in Au for b in Au))
s1=tuple(32 if x==32 else (x&24)|((x+1)&7) for x in range(33)); assert s1 in Au
def cyc(f):
    seen=set();c=[]
    for x in range(33):
        if x in seen: continue
        o=[x];seen.add(x)
        while f[o[-1]]!=x: o.append(f[o[-1]]);seen.add(o[-1])
        if len(o)>1:c.append('('+' '.join(str(v+1) for v in o)+')')
    return ''.join(c)
gen=set()
g=[I]
while g:
    x=g.pop()
    if x in gen: continue
    gen.add(x); g.append(mul(s1,x))
t=min((f for f in Au if f not in gen),key=lambda f:(order(f),f)); inv=next(f for f in Au if mul(f,s1)==I); c=mul(mul(t,s1),next(f for f in Au if mul(f,t)==I))
p=I;e=0
while p!=c: p=mul(s1,p);e+=1
print('generators, people numbered 1..33:\n  s =',cyc(s1),'\n  t =',cyc(t),'\n  order(t) =',order(t),', t s t^-1 = s^%d'%e)
rd=lambda f:[next(j+1 for j,r in enumerate(P) if key([r])==key([apply(f,[P[i]])[0]])) for i in range(8)]
print('  rounds 1..8 are sent by s to',rd(s1),'and by t to',rd(t))
orb=[];seen=set()
for x in range(33):
    if x not in seen: o={f[x] for f in Au};seen|=o;orb.append(sorted(v+1 for v in o))
print('orbits on people:',orb)
nm=never_met(P); print('number of people never met = number of times in a group of 4:',{k:[p+1 for p in nm if len(nm[p])==k] for k in (0,2,4)})
print('the 32 pairs that never meet:',' '.join(f'{p+1}-{q+1}' for p in nm for q in nm[p] if p<q))
# ---- complete enumeration
ex=lambda x,k:x if x==32 else (x&24)|((x+k)&7)
J=[]
for l in open(join):
    a,b=[par(h) for h in l.split(';')]; J.append([[[ex(p,k) for p in g] for g in R] for R in (a,b) for k in range(4)])
K={key(s) for s in J}; print('complete enumeration (join44):',len(J),'schedules | distinct',len(K),'| all valid',all(map(valid,J)))
print('  isomorphic to the published one:',sum(bool(isos(s,P,True)) for s in J),'of',len(J))
# maps that keep the normal form of MATHEMATICS.md section 5: do they connect all schedules?
mp=lambda f:tuple(f(x) if x<32 else 32 for x in range(33))
gens=[mp(lambda x,c=c:x^4 if x>>3==c else x) for c in range(4)]+[mp(lambda x:x^8 if x<16 else x),mp(lambda x:x^8 if x>=16 else x),mp(lambda x:x^16)]
gens+=[mp(lambda x,k=k:(x&24)|((x&7)*k&7)) for k in (3,5,7)]+[mp(lambda x:(x&24)|((x+1)&7) if x<16 else x)]
at={key(s):s for s in J}; first=key(J[0]); reach={first}; todo=[first]
while todo:
    x=at[todo.pop()]
    for f in gens:
        y=key(apply(f,x)); assert y in at, 'the enumeration would be incomplete'
        if y not in reach: reach.add(y); todo.append(y)
print('  reached from one schedule by maps that keep the normal form:',len(reach),'of',len(J))
nf=[]
for i,s in enumerate(S):  # bring the logged solutions to join44's normal form when they already contain its two infinity groups
    nf.append(key(s) in K)
print('  logged solutions found literally in the enumeration:',sum(nf),'of',len(S))
try:
    import igraph
    def cert(s):
        adj,col=graph(s); g=igraph.Graph([(a,b) for a in range(97) for b in adj[a] if a<b])
        return tuple(sorted(tuple(sorted(e)) for e in g.permute_vertices(g.canonical_permutation(color=col)).get_edgelist()))
    print('second method, igraph',igraph.__version__,'(BLISS canonical form): classes',len({cert(s) for s in J+S+[P]}))
except ImportError: print('igraph not installed: optional second method skipped')
if out!='-':
    os.makedirs(out,exist_ok=True)
    with open(out+'/all_16_solutions.txt','w') as f:
        f.write('The 16 schedules printed by the solver, in printed order. People are numbered 1..33 (solver label + 1).\nOne line per round, groups separated by |. All 16 are equivalent under relabelling; see MATHEMATICS.md section 7.\n')
        for i,(s,m) in enumerate(zip(S,maps),1):
            f.write(f'\n=== Solution {i}'+('  (this is the published schedule)' if key(s)==key(P) else '')+'\n')
            for r in s: f.write(' | '.join(' '.join(str(p+1) for p in sorted(g)) for g in sorted(r,key=lambda g:(len(g),min(g))))+'\n')
            f.write('Relabelling to the published schedule (person 1,2,...,33 becomes): '+' '.join(str(x+1) for x in m[0])+'\n')
    json.dump({'labels':'people 0..32','solutions':S,'map_to_published':[m[0] for m in maps]},open(out+'/all_16_solutions.json','w'))
