"""Launch or resume the section-by-section computation for D = 28 or 31."""
import argparse
import pathlib
import subprocess

DIMS = {28: (8000000000,12288,65536,12288),31:(40000000000,12288,65536,12288)}
def verify(text, d, first, end):
    a,w,l,p=DIMS[d]
    total=(a+5)//2//l+1
    lines=text.splitlines()
    header=f'A={a} W={w} D={d} len={l} pad={p} sections=[{first},{end}) total={total}'
    if not lines or lines[0]!=header or len(lines)!=end-first+2:
        raise ValueError('Unexpected header or incomplete output')
    for k,row in enumerate(lines[1:-1],first):
        fields=row.split()
        if len(fields)!=8 or int(fields[0])!=k or fields[1]!='ok':
            raise ValueError(f'Section {k} inconclusive or missing')
        m,b,v,t,blocks=map(int,fields[2:7])
        lo=max(0,k*l-p)
        if not (0<=m<w-6 and 0<=b+lo<=(a+m)//2 and (not lo or b>=6)
                and b+lo<(k+1)*l+p-6 and 0<v<=t<=1024*blocks):
            raise ValueError(f'Implausible counts or coordinates at section {k}')
    if not lines[-1].startswith(('PASS ','PARTIAL ')):
        raise ValueError('Bad status')
    return lines[1:-1]

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('D',type=int,choices=[28,31])
    parser.add_argument('folder',type=pathlib.Path)
    parser.add_argument('--check-only',action='store_true')
    args=parser.parse_args()
    d=args.D
    a,w,l,p=DIMS[d]
    total=(a+5)//2//l+1
    folder=args.folder
    folder.mkdir(exist_ok=True,parents=True)
    exe=pathlib.Path(__file__).resolve().parent/f'sections{d}'
    peak=-1
    visits=0
    for first in range(0,total,1000):
        end=min(first+1000,total)
        path=folder/f'run{first}.log'
        if not path.exists() and not args.check_only:
            temp=path.with_suffix('.tmp')
            with temp.open('w') as out:
                subprocess.run([str(exe),*map(str,[a,w,l,p,first,end])],stdout=out,check=True)
            verify(temp.read_text(),d,first,end)
            temp.rename(path)
        lines=verify(path.read_text(),d,first,end)
        peak=max(peak,max(int(line.split()[2]) for line in lines))
        visits+=sum(int(line.split()[4]) for line in lines)
        print(f'{end}/{total} sections complete, maximum row {peak}',flush=True)
    print(f'PASS D={d} visits={visits} last={peak} radius={a+peak}')

if __name__=='__main__':
    main()
