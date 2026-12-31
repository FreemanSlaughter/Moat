"""Typeset the note with ReportLab from the verified log."""
from pathlib import Path
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.colors import HexColor
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.styles import ParagraphStyle
from reportlab.platypus import Paragraph
from check27 import A, N, read_log

out=Path('output/pdf')
out.mkdir(exist_ok=True,parents=True)
rows=read_log('result27.txt')
dest=str(out/'eisenstein-moat.pdf')
peak=max(range(N),key=lambda i:rows[i][0])
m,b=rows[peak][:2]
visits,tests=[sum(r[i] for r in rows) for i in (2,3)]
for name,file in [('S','Sans'),('B','Sans-Bold'),('R','Serif'),('I','Serif-Italic'),('C','SansMono')]:
    pdfmetrics.registerFont(TTFont(name,'/usr/share/fonts/truetype/dejavu/DejaVu'+file+'.ttf'))
c=Canvas(dest,pagesize=(612,792),invariant=1)
c.setTitle('A square-root-of-27 moat for Eisenstein primes')
c.setAuthor('Computational proof')
ink='#112F41'; teal='#006C68'; gold='#A04019'; gray='#436175'; light='#CFDDE0'; panel='#EAF5F2'
L=52
def label(x,y,s,f='S',size=10,col=ink,where='left'):
    c.setFillColor(HexColor(col)); c.setFont(f,size)
    {'left':c.drawString,'mid':c.drawCentredString,'right':c.drawRightString}[where](x,792-y,s)
def line(x,y,u,v,col=light,width=.7):
    c.setStrokeColor(HexColor(col)); c.setLineWidth(width); c.line(x,792-y,u,792-v)
def box(x,y,w,h,col):
    c.setFillColor(HexColor(col)); c.rect(x,792-y-h,w,h,stroke=0,fill=1)
def par(s,y,size=10.8,lh=16.2,x=L,w=508,font='R',col=ink):
    p=Paragraph(s,ParagraphStyle('p',fontName=font,fontSize=size,leading=lh,textColor=HexColor(col)))
    _,h=p.wrap(w,1000)
    p.drawOn(c,x,792-y-h)
    return y+h
def header(i,tag):
    label(L,40,'NUMBER THEORY     /     COMPUTATIONAL PROOF', 'B',8.3,teal)
    label(560,40,tag,'B',8.3,gray,'right')
    line(L,51,560,51)
    line(L,748,560,748)
    label(L,766,'Eisenstein prime walks','S',8.8,gray)
    label(560,766,f'{i}   /   3','B',8.8,teal,'right')
def sub(s,y):
    label(L,y+12,s,'B',13.3,teal)
    return y+20
def eq(s,y):
    label(306,y+14,s,'R',12,ink,'mid')
    return y+24
def end(y):
    print('last content position',round(y,1))
    assert y<745
    c.showPage()

header(1,'RESULT')
label(L,99,'A √27 moat for Eisenstein primes','B',23.7)
y=par('How far can one travel from the origin by stepping only on Eisenstein primes? The computation below excludes every jump bound strictly below √28.',117,11.4,17)
y+=18
box(L,y,508,88,panel)
box(L,y,3,88,teal)
label(67,y+23,'THEOREM','B',9,teal)
par(f'Every walk starting at 0 and continuing on Eisenstein primes, with all jumps of length at most √27, stays in the closed disk of radius {A+m:,} centered at 0.',y+32,11.2,16,x=67,w=476)
y+=108
y=sub('The finite obstruction',y)
y=par('Fold the lattice into a 30° sector. A walk to infinity must cross an 8,192-row strip in this sector. Each jump changes the row by at most six. Start the search from every possible entry in rows 0 through 5, including entries that may be unreachable from the origin.',y)
y=par(f'The search covered all {N:,} sections of the strip. The furthest row reached was {m:,}. To leave the far side a walk must reach at least row 8,186.',y+8)
y+=25
label(L,y,'Greatest row reached across the strip','B',11.2)
y+=34
x0,x1=92,560
base=y+115
def pos(t): return base-115*t/8186
for val in [0,2000,4000,6000,8186]:
    line(x0,pos(val),x1,pos(val),gold if val==8186 else light,1 if val==8186 else .6)
    label(x0-8,pos(val)+3,f'{val:,}','S',8.7,gold if val==8186 else gray,'right')
label(x1,y-6,'First possible exit row','B',8.5,gold,'right')
group=16
dx=(x1-x0)*group/N
for j in range(0,N,group):
    top=max(r[0] for r in rows[j:j+group])
    box(x0+dx*(j//group),pos(top),dx-.4,base-pos(top),teal)
px=x0+dx*((peak//group)+.5)
side=1 if px<335 else -1
line(px,pos(m)-1,px+side*12,pos(m)-17,teal,1)
label(px+side*15,pos(m)-15,f'Peak row {m:,}','B',9,teal,'left' if side==1 else 'right')
for k in [0,1000,2000,3000,3814]:
    label(x0+(x1-x0)*k/(N-1),base+14,f'{k:,}','S',8.6,gray,'mid')
label((x0+x1)/2,base+30,'Section index','S',9,gray,'mid')
y=par('Each bar gives the maximum for up to 16 consecutive sections. The vertical scale shows the row index measured from the inner edge.',base+40,9,12.6,font='S',col=gray)
y=sub('What this proves about the next jump',y+17)
y=par('The next possible squared jump length is 28, attained by (6, 2). A later calculation in this repository gives an explicit bound at √28. The literature notes explain why every finite jump limit admits a moat.',y)
end(y)

header(2,'PROOF')
label(L,96,'Why the search suffices','B',22)
y=sub('1    Fold into a sector',120)
y=par('Write ω = (−1 + i√3)/2 and z = a + bω for integer a and b. Reflect and rotate each point into the sector with angles from 0 to π/6. These transformations use conjugation and multiplication by units, so they preserve the lattice, primes and radii. On angles this folding takes distance to the nearest multiple of π/3. That distance is 1-Lipschitz on the circle. By the cosine rule folding cannot enlarge a jump. Fix 0 and suppress repeated consecutive images.',y)
y=par('In the sector, 0 ≤ 2b ≤ a. The norm therefore satisfies',y+6)
y=eq('3a²/4  ≤  N(z) = a² − ab + b²  ≤  a².',y+3)
y=sub('2    Bound the movement in each coordinate',y+11)
y=par('A displacement (u, v) with squared length at most 27 satisfies',y)
y=eq('27  ≥  u² − uv + v²  =  (v − u/2)² + 3u²/4.',y+3)
y=par('Thus |u| ≤ 6, and |v| ≤ 6 by symmetry. Enumerating this square gives 96 nonzero displacements, including (6, 3) at equality.',y+3)
y=sub('3    Identify a necessary crossing',y+13)
y=par('Set A = 1,000,000,000. Use the strip A ≤ a &lt; A + 8,192, numbered by row r = a − A. Suppose a folded walk first reaches a ≥ A + 8,192. After its last visit to a &lt; A before that exit, it must enter in rows 0 to 5. Its final vertex before exiting must be in rows 8,186 to 8,191. Between these two vertices it stays inside the strip.',y)
y=sub('4    Cover every possible entry',y+13)
y=par('Partition the b coordinates of the entries into intervals [kL, (k + 1)L) with L = 131,072 and 0 ≤ k ≤ 3,814. They cover every possible seed because b ≤ ⌊(A + 5)/2⌋ = 500,000,002. Search each interval from all its candidate entries, extending the search region by 8,192 on both sides and clipping to the sector.',y)
y=par('A section fails if the search reaches any of the last six rows or the six columns next to either artificial side. Thus a successful search misses no continuation into a neighboring section. The real boundary b = 0 is included.',y+6)
y=par(f'All sections passed. Applying the same last-entry argument to any point reached within the strip gives a ≤ A + {m:,}. Since |z| ≤ a and folding preserves radii, this proves the theorem.',y+6)
y=par('In particular, every prime outside the component of 0 lies at least √28 from every vertex inside it. A closer prime would be joined by an allowed edge.',y+7)
end(y)

header(3,'VERIFICATION')
label(L,96,'How to reproduce the calculation','B',21)
y=sub('A candidate set containing every prime',119)
y=par('An Eisenstein prime divides its own norm and hence some rational prime p. Taking norms shows that it either has norm p or is associated to p. In the latter case p must be inert, so p ≡ 2 (mod 3). Its only associate in the folded sector is on b = 0.',y)
y=par('For b &gt; 0, form n = a² − ab + b². Reject n divisible by any rational prime p ≤ 700. This is safe since n ≥ 3A²/4. The fast version marks b ≡ da (mod p) for all roots of d² − d + 1 ≡ 0 (mod p). For a prime with no root, it marks only simultaneous multiples of p. These rules follow by dividing the norm by a² modulo p when p does not divide a, and checking b² otherwise.',y+7)
y=par('On b = 0 keep only odd a ≡ 2 (mod 3) and use n = a. In both cases require 2<super>n−1</super> ≡ 1 (mod n). Every possible prime passes by Fermat’s little theorem. Retaining any pseudoprime can only create extra paths, so the conclusion is unconditional.',y+7)
y=sub('Exhaustive search',y+14)
y=par('Start with all passing entries for the section. Repeatedly take one reached vertex and test every previously untested neighbor inside the strip. Add each passing neighbor to the work list. Stop with no crossing only when the work list and all batches of pending tests are empty.',y)
y=par(f'The run made {visits:,} candidate visits across sections. Overlaps can count a point more than once. The highest row occurred in section {peak:,}, at b = {b:,}. A second implementation checked that section and seven others with explicit jumps, trial division by the small primes and direct modular exponentiation.',y+7)
y=sub('Reproduction commands',y+14)
y=par('Use a 64-bit Linux system with GCC, OpenMP and Python 3. Run these commands in the directory containing the source and saved logs.',y,size=10.1,lh=14.8)
y+=10
box(L,y,508,91,'#F0F4F6')
for j,s in enumerate(['g++ -std=c++17 -O3 -march=native -fopenmp sections.cpp -o sections',
                      'g++ -std=c++17 -O3 reference27.cpp -o reference27',
                      'export OMP_NUM_THREADS=4',
                      './sections 1000000000 8192 131072 8192 0 0 > rerun.txt',
                      'python3 check27.py --rerun rerun.txt --reference ./reference27']):
    label(64,y+17+15*j,s,'C',9.1)
y+=103
y=par('The log checker verifies coverage, counters and maximum row. The rerun compares every section with the saved computation. The independent implementation compares selected sections. The supplied source also includes a test of the fast modular arithmetic.',y,9.1,13.7,font='S',col=gray)
end(y)
c.save()
