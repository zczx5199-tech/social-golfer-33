import itertools,sys
from collections import Counter
def comp(a,b): return tuple(a[i] for i in b)
def closure(gs,n):
    e=tuple(range(n)); S={e}; fr=[e]
    while fr:
        nf=[]
        for x in fr:
            for g in gs:
                y=comp(g,x)
                if y not in S: S.add(y); nf.append(y)
        fr=nf
    return frozenset(S)
def cyc(n,*cs):
    p=list(range(n))
    for c in cs:
        for i in range(len(c)): p[c[i]]=c[(i+1)%len(c)]
    return tuple(p)
GR={'Z2':(2,[cyc(2,(0,1))]),'Z3':(3,[cyc(3,(0,1,2))]),'Z4':(4,[cyc(4,(0,1,2,3))]),'V4':(4,[cyc(4,(0,1)),cyc(4,(2,3))]),
'Z6':(5,[cyc(5,(0,1,2)),cyc(5,(3,4))]),'S3':(3,[cyc(3,(0,1,2)),cyc(3,(0,1))]),
'Z8':(8,[cyc(8,tuple(range(8)))]),'Z4xZ2':(6,[cyc(6,(0,1,2,3)),cyc(6,(4,5))]),'Z2^3':(6,[cyc(6,(0,1)),cyc(6,(2,3)),cyc(6,(4,5))]),
'D4':(4,[cyc(4,(0,1,2,3)),cyc(4,(0,2))]),
'Q8':(8,[cyc(8,(0,1,2,3),(4,5,6,7)),cyc(8,(0,4,2,6),(1,7,3,5))])}
def order(g):
    e=tuple(range(len(g)));k=1;x=g
    while x!=e: x=comp(g,x);k+=1
    return k
OK2={0:{1,3,5},2:{1,3,5,7},4:{1,3,5,7},6:{1,3,5,7},8:{1,3}}
def setup(nm):
    n,gs=GR[nm]; G=sorted(closure(gs,n)); 
    subs={closure([],n)}
    for k in (1,2,3):
        for t in itertools.combinations(G,k): subs.add(closure(t,n))
    inv={g:tuple(sorted(range(n),key=lambda i:g[i])) for g in G}
    cls=[];seen=set()
    for K in sorted(subs,key=lambda s:(len(s),sorted(s))):
        if K in seen: continue
        cls.append(K)
        for g in G: seen.add(frozenset(comp(comp(g,k),inv[g]) for k in K))
    acts=[]
    for K in cls:
        cos=[];ix={}
        for g in G:
            c=frozenset(comp(g,k) for k in K)
            if c not in ix: ix[c]=len(cos);cos.append(c)
        acts.append([[ix[frozenset(comp(g,x) for x in c)] for c in cos] for g in G])
    return G,cls,acts
def autos(G):
    # automorphisms by brute force over generator images
    e=[g for g in G if order(g)==1][0]; n=len(e)
    for k in range(1,4):
        gen=next((t for t in itertools.combinations(G,k) if len(closure(t,n))==len(G)),None)
        if gen: break
    res=[]
    for im in itertools.permutations(G,len(gen)):
        if any(order(a)!=order(b) for a,b in zip(gen,im)): continue
        m={e:e};fr=[e];ok=True
        while fr and ok:
            nf=[]
            for x in fr:
                for g,h in zip(gen,im):
                    y=comp(g,x);z=comp(h,m[x])
                    if y in m:
                        if m[y]!=z: ok=False;break
                    else: m[y]=z;nf.append(y)
                if not ok:break
            fr=nf
        if ok and len(set(m.values()))==len(G): res.append(m)
    return res
def enum(nm):
    G,cls,acts=setup(nm); sz=[len(G)//len(K) for K in cls]; ords=[order(g) for g in G]
    fx=[[sum(p[i]==i for i in range(len(p))) for p in a] for a in acts]
    # class permutation by automorphisms
    def cid(K):
        for i,L in enumerate(cls):
            if len(L)==len(K):
                for g in G:
                    gi=tuple(sorted(range(len(g)),key=lambda j:g[j]))
                    if frozenset(comp(comp(g,k),gi) for k in K)==L: return i
    aps=set(tuple(cid(frozenset(m[k] for k in K)) for K in cls) for m in autos(G))
    def multis(total,lim):
        out=[]
        def go(i,left,cur,f):
            if i==len(cls):
                if left==0: out.append((tuple(cur),tuple(f)))
                return
            j=len(cls)-1-i
            for c in range(left//sz[j]+1):
                nf=[a+c*b for a,b in zip(f,fx[j])]
                if any(o==2 and x>lim for o,x in zip(ords,nf)): break
                go(i+1,left-c*sz[j],cur+[c],nf)
        go(0,total,[],[0]*len(G)); return [(m[::-1],f) for m,f in out]
    rounds=multis(8,8); pts=multis(33,7); res=[];seen=set()
    for rm,rf in rounds:
        for pm,pf in pts:
            ok=True
            for o,k,f in zip(ords,rf,pf):
                if o==2 and (k%2 or f not in OK2[k]): ok=False;break
                if o==3 and (k,f)!=(2,6): ok=False;break
            if not ok: continue
            key=min((tuple(rm[a.index(i)] for i in range(len(cls))),tuple(pm[a.index(i)] for i in range(len(cls)))) for a in aps)
            if key in seen: continue
            seen.add(key); res.append((rm,pm))
    return G,acts,res
def write(nm,fn):
    G,acts,res=enum(nm); out=[]
    def build(m,gi):
        r=[];off=0
        for a,c in zip(acts,m):
            for _ in range(c): r+= [off+x for x in a[gi]]; off+=len(a[gi])
        return r
    for rm,pm in res:
        out.append(f"{nm}:r{'.'.join(map(str,rm))}:p{'.'.join(map(str,pm))} {len(G)}")
        for gi in range(len(G)): out.append(' '.join(map(str,build(pm,gi)+build(rm,gi))))
    open(fn,'w').write(f"{len(res)}\n"+'\n'.join(out)+'\n'); print(nm,len(res),flush=True)
if __name__=='__main__':
    for nm in sys.argv[1:]: write(nm,nm+'.txt')
