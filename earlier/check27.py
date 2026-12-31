"""Check coverage and summaries, optionally against a rerun and/or a reference binary."""
import argparse
from pathlib import Path
import subprocess

A, W, L, P = 10**9, 8192, 131072, 8192
N = (A + 5) // 2 // L + 1
HEADER = f"A={A} W={W} D=27 len={L} pad={P} sections=[0,{N}) total={N}"

def read_log(file):
    lines = Path(file).read_text().splitlines()
    if len(lines)!=N+2 or lines[0]!=HEADER:
        raise ValueError(f"Expected {N} sections with header {HEADER}")
    data = []
    for k, line in enumerate(lines[1:-1]):
        idx,status,m,b,visits,tests,blocks,elapsed = line.split()
        if int(idx)!=k or status!='ok':
            raise ValueError(f"Missing or inconclusive section {k}")
        m,b,visits,tests,blocks = map(int,(m,b,visits,tests,blocks))
        if not (0 <= m < W-6 and max(0,k*L-P) <= b < (k+1)*L+P and 2*b<=A+m):
            raise ValueError(f"Invalid reported extremum at section {k}")
        if not 0 < visits <= tests <= blocks*1024:
            raise ValueError(f"Invalid counts at section {k}")
        data.append((m,b,visits,tests,blocks))
    k = max(range(N),key=lambda i:data[i][0])
    m,b=data[k][:2]
    v,t,s = (sum(row[i] for row in data) for i in range(2,5))
    summary=f"PASS [0,{N}) visits={v} tests={t} blocks={s} last={m} arg={b}"
    if lines[-1].split(' elapsed=')[0]!=summary:
        raise ValueError("Summary disagrees with section data")
    print(summary)
    print(f"Maximum in section {k}. Radius bound {A+m}.")
    return data

def check_ref(data,rows):
    checked=[]
    for line in rows.splitlines():
        k,m,v,t=map(int,line.split())
        if not 0<=k<N or (m,v,t)!=(data[k][0],*data[k][2:4]):
            raise ValueError(f"Independent reference disagrees at section {k}")
        checked.append(k)
    peak=max(range(N),key=lambda i:data[i][0])
    if not {0,1,953,1907,2861,3813,3814,peak}<=set(checked):
        raise ValueError("Incomplete reference sample")
    print(f"Independent checks match for sections {sorted(set(checked))}.")

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--rerun',help='log from a new full run of sections.cpp')
    parser.add_argument('--reference',help='path to the compiled reference27.cpp')
    args=parser.parse_args()
    here=Path(__file__).resolve().parent
    saved=read_log(here/'result27.txt')
    ref=(here/'reference27.txt').read_text()
    check_ref(saved,ref)
    if args.rerun and read_log(args.rerun)!=saved:
        raise ValueError("Section data changed")
    if args.reference:
        indices=[line.split()[0] for line in ref.splitlines()]
        check_ref(saved,subprocess.check_output([str(Path(args.reference).resolve()),*indices],text=True))
