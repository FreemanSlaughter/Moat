"""Small independent checks. Give the path of the compiled verifier."""
from math import isqrt
import os
import re
import subprocess
import sys

def prime(n):
    return n >= 2 and all(n % p for p in range(2, isqrt(n) + 1))

def reference(A, W, D):
    h = isqrt(4*D//3)
    def isprime(a, b):
        return (prime(a) and a%3==2) if not b else prime(a*a-a*b+b*b)
    todo = {(a,b) for a in range(A,A+h) for b in range(a//2+1) if isprime(a,b)}
    seen = todo.copy()
    moves = [(i,j) for i in range(-h,h+1) for j in range(-h,h+1) if i*i-i*j+j*j<=D]
    while todo:
        a,b=todo.pop()
        if a>=A+W-h:
            return None
        for i,j in moves:
            c,d=a+i,b+j
            if c>=A and 0<=2*d<=c and (c,d) not in seen and isprime(c,d):
                seen.add((c,d))
                todo.add((c,d))
    return len(seen),max(a for a,b in seen)-A

for A,W,D in [(129,64,1),(193,96,3),(501,96,4),(1024,150,7),
              (1103,128,9),(2111,64,12),(601,80,19),(4096,64,25),(399,60,27),(666,64,28)]:
    ref = reference(A,W,D)
    for T in (16,W):
        proc = subprocess.run([sys.argv[1],*map(str,[A,W,D,T])], env=dict(os.environ,OMP_NUM_THREADS='2'),capture_output=True,text=True)
        if ref is None:
            assert proc.returncode==1 and 'Inconclusive' in proc.stdout,proc
        else:
            match=re.search(r'visited=(\d+) last=(-?\d+)', proc.stdout)
            assert proc.returncode==0 and match and tuple(map(int,match.groups()))==ref,(ref,proc)
    print(A,W,D,ref)
