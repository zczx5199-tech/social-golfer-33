"""NEW FILE (reproducibility package). Validity and isomorphism tests for schedules; standard library only.

A schedule is a list of 8 rounds, a round a list of 7 groups, a group a list of people 0..32.
Two schedules are isomorphic if some relabelling of the 33 people maps the set of rounds of one onto the set of
rounds of the other (the order of rounds, and of groups in a round, is ignored).
Method: graph people - groups - rounds, colour refinement + individualisation. Every isomorphism returned has been
checked directly on the schedules; "not isomorphic" is concluded only after all candidate images are exhausted.
"""
from collections import Counter

def key(s): return frozenset(frozenset(frozenset(g) for g in r) for r in s)
def apply(f,s): return [[[f[p] for p in g] for g in r] for r in s]

def valid(s,n=33):
    seen=Counter()
    for r in s:
        if sorted(map(len,r))!=[4,4,5,5,5,5,5] or sorted(p for g in r for p in g)!=list(range(n)): return False
        for g in r:
            for a in g:
                for b in g:
                    if a<b: seen[a,b]+=1
    return len(s)==8 and len(seen)==496 and max(seen.values())==1

def graph(s):
    adj=[set() for _ in range(33+56+8)]; n=33; col=[0]*33+[1]*56+[2]*8
    for i,r in enumerate(s):
        for g in r:
            adj[n].add(89+i); adj[89+i].add(n)
            for p in g: adj[n].add(p); adj[p].add(n)
            n+=1
    return adj,col

def refine(adj,col):
    k=len(set(col)); trace=[]
    while True:
        sig=[(col[v],tuple(sorted(col[w] for w in adj[v]))) for v in range(len(adj))]
        names={x:i for i,x in enumerate(sorted(set(sig)))}
        col=[names[x] for x in sig]; trace.append(tuple(sorted(Counter(sig).items())))
        if len(names)==k: return col,trace
        k=len(names)

def isos(s,t,first_only=False):
    """all isomorphisms s -> t, as tuples f with f[p] = image of person p"""
    A,ca=graph(s); B,cb=graph(t); target=key(t); out=[]
    def go(ca,cb):
        ca,ta=refine(A,ca); cb,tb=refine(B,cb)
        if ta!=tb: return False
        cells={}
        for v in range(33): cells.setdefault(ca[v],[]).append(v)
        big=[c for c in cells if len(cells[c])>1]
        if not big:
            inv={cb[v]:v for v in range(33)}; f=tuple(inv[ca[v]] for v in range(33))
            if key(apply(f,s))==target: out.append(f); return first_only
            return False
        c=min(big,key=lambda c:len(cells[c])); v=cells[c][0]; new=max(ca)+1
        a2=list(ca); a2[v]=new
        for w in range(33):
            if cb[w]==c:
                b2=list(cb); b2[w]=new
                if go(a2,b2): return True
        return False
    go(ca,cb); return out

def never_met(s):
    met={(a,b) for r in s for g in r for a in g for b in g}
    return {p:[q for q in range(33) if q!=p and (p,q) not in met] for p in range(33)}
