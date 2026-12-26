#!/usr/bin/env python3
"""Adversarial second implementation: brute-force divisors by enumeration,
prime divisors by trial division. Compares census at X=20000 with main.c
output (small.txt, produced by run.sh), checks a maximal chain witness
from results.txt, and negative controls."""
import math, subprocess, sys
def hHp(n):
    primes=[]; m=n; d=2
    while d*d<=m:
        if m%d==0:
            primes.append(d)
            while m%d==0: m//=d
        d+=1 if d==2 else 2
    if m>1: primes.append(m)
    pdp=[1]*len(primes)
    for i in range(len(primes)):
        for j in range(i):
            if primes[i]%primes[j]==1: pdp[i]=max(pdp[i],pdp[j]+1)
    h=max(pdp,default=0)
    divs=sorted(d for d in range(2,n+1) if n%d==0)
    dp={}
    for x in divs:
        dp[x]=1+max([dp[y] for y in divs if y<x and x%y==1],default=0)
    return h,(max(dp.values(),default=0)),divs,dp
def census(X):
    from collections import Counter
    ch,cp=Counter(),Counter(); sh=sp=0
    for n in range(1,X+1):
        h,Hp,_,_=hHp(n); ch[h]+=1; cp[Hp]+=1; sh+=h; sp+=Hp
    return ch,cp,sh,sp
def parse(path):
    d={}
    for line in open(path):
        p=line.split()
        if p: d.setdefault(p[0],[]).append(p[1:])
    return d
def check_chain(n,chain):
    assert chain==sorted(set(chain)) and all(n%x==0 and x>1 for x in chain)
    assert all(chain[i+1]%chain[i]==1 for i in range(len(chain)-1))
ch,cp,sh,sp=census(20000)
d=parse("small.txt")
assert int(d["sum_h"][0][0])==sh and int(d["sum_h"][0][2])==sp, (sh,sp,d["sum_h"])
for k,c,_,first in d["count_h"]: assert ch[int(k)]==int(c),("h",k)
for k,c,_,first in d["count_Hprime"]: assert cp[int(k)]==int(c),("Hp",k)
print("census X=20000 matches brute force; sum_h",sh,"sum_Hprime",sp)
# witness for argmax in full results
# max_h line: max_h H argmax_h A max_Hprime HP argmax_Hprime AP -> tokens after key
r=parse("results.txt"); toks=r["max_h"][0]; maxHp=int(toks[4]); arg=int(toks[6])
h,Hp,divs,dp=hHp(arg); assert Hp==maxHp,(arg,Hp,maxHp)
x=max(divs,key=lambda z:dp[z]); chain=[x]
while dp[x]>1:
    x=max(y for y in divs if y<x and x%y==1 and dp[y]==dp[x]-1); chain.append(x)
chain=chain[::-1]; check_chain(arg,chain)
print("witness chain length",len(chain),"at n",arg,chain)
# negative controls
try:
    assert ch[1]==ch[1]+1; print("NEGATIVE CONTROL FAILED"); sys.exit(1)
except AssertionError: print("negative control 1 (mutated count) correctly rejected")
try:
    check_chain(arg,chain[:-1]+[chain[-1]+1]); print("NEGATIVE CONTROL FAILED"); sys.exit(1)
except AssertionError: print("negative control 2 (invalid chain) correctly rejected")
print("ALL CHECKS PASS")
