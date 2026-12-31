"""Validate a set of logs, report coverage, compare reruns and check independent samples."""
import argparse
from math import isqrt
import pathlib
import re
import subprocess

DIR=pathlib.Path(__file__).resolve().parent
A=8_000_000_000
L=65536
W=P=12288
N=(A+5)//2//L+1
assert N==61036
header=re.compile(f'A={A} W={W} D=28 len={L} pad={P} '+r'sections=\[(\d+),(\d+)\) '+f'total={N}')

def logs(files,partial=False):
    data={}
    for file in files:
        lines=file.read_text().splitlines()
        if not lines and partial: continue
        start=end=0
        for line in lines:
            info=header.fullmatch(line)
            if info:
                start,end=map(int,info.groups())
                if not 0<=start<end<=N: raise ValueError(f'Bad section range in {file}')
                continue
            if line.startswith(('PASS ','PARTIAL ')): continue
            parts=line.split()
            if len(parts)!=8 or parts[1]!='ok': raise ValueError(f'Unexpected status {line}')
            k,m,arg,v,t,blocks=map(int,[parts[0],*parts[2:7]])
            if k in data or not start<=k<end: raise ValueError(f'Bad section index {k}')
            lo=max(0,k*L-P)
            b=lo+arg
            if not (0<=m<W-6 and 0<=b<=(A+m)//2 and (lo==0 or b>=lo+6) and b<(k+1)*L+P-6):
                raise ValueError(f'Invalid extremum in section {k}')
            if not 0<v<=t<=blocks*1024: raise ValueError(f'Bad counts in {k}')
            data[k]=m,b,v,t,blocks
    if not partial and len(data)!=N: raise ValueError('Missing section(s)')
    return data

def describe(data):
    k=max(sorted(data),key=lambda j:data[j][0])
    m,b=data[k][:2]
    v,t,s=(sum(r[i] for r in data.values()) for i in (2,3,4))
    print(f'{len(data)}/{N} sections, {v:,} visits, {t:,} tests, {s:,} blocks')
    print(f'Farthest row {m:,} in section {k:,}, attained at b={b:,}')
    if len(data)==N: print(f'PASS. Radius bound {A+m:,}.')
    return k

def sample(data,lines):
    indices=[]
    for line in lines.splitlines():
        k,m,v,t=map(int,line.split())
        if (m,v,t)!=(data[k][0],*data[k][2:4]):
            raise ValueError(f'Independent check disagrees for {k}')
        indices.append(k)
    if not {0,1,999,1000,10172,20345,30517,40690,50862,61034,61035,
             max(sorted(data),key=lambda j:data[j][0])} <= set(indices):
        raise ValueError('Reference sample incomplete')
    print(f'Independent comparisons agree for {len(set(indices))} sections.')
    return indices

def radius(data, line):
    """Check the radial refinement against the saved or recomputed section 0."""
    k,m,v,t,a,b=map(int,line.split())
    if k!=0 or (m,v,t)!=(data[0][0],*data[0][2:4]):
        raise ValueError('Radial check disagrees with section 0')
    if not (A<=a<=A+m and 0<=b<L+P-6 and 2*b<=a):
        raise ValueError('Invalid radial maximizer')
    # In the sector |z| <= a-b/4. For k>0 use the padded left edge
    # and the greatest a reported anywhere in that section.
    if any(4*data[j][0]>=j*L-P for j in range(1,N)):
        raise ValueError('A section other than 0 could extend to radius A')
    norm=a*a-b*(a-b)
    if norm<A*A:
        raise ValueError('Expected a section 0 candidate at radius >= A')
    print(f'Radial upper bound on squared distance: {norm:,}.')
    print(f'Every reachable vertex has modulus < {isqrt(norm)+1:,}.')
    return a,b

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--logs',nargs='+',type=pathlib.Path,help='one or several raw output logs')
    p.add_argument('--partial',action='store_true',help='report interim coverage only')
    p.add_argument('--reference',help='compiled reference28.cpp to run')
    args=p.parse_args()
    if args.partial:
        describe(logs(args.logs,True))
    else:
        saved=logs([DIR/'result28.txt'])
        describe(saved)
        ids=sample(saved,(DIR/'reference28.txt').read_text())
        tip=radius(saved,(DIR/'radius28.txt').read_text())
        if args.logs:
            run=logs(args.logs)
            if run!=saved: raise ValueError('The new run differs from the saved log')
            print('Supplied logs match every saved section.')
        if args.reference:
            exe=str(pathlib.Path(args.reference).resolve())
            sample(saved,subprocess.check_output([exe,*map(str,ids)],text=True))
            if radius(saved,subprocess.check_output([exe,'--radius'],text=True))!=tip:
                raise ValueError('Radial maximizer differs from saved result')
