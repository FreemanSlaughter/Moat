"""Regenerate rows.svg directly from the complete log with Python 3.8+."""
from check import DIR, N, W, logs

data = logs([DIR / "result28.txt"])
peak = max(range(N), key=lambda i: data[i][0])
row = data[peak][0]
exit_row = W - 6
group = 256
ink, muted, rule, green, red = "#112f41", "#466170", "#d7e3e8", "#006c68", "#a04019"
svg = [
    '<svg xmlns="http://www.w3.org/2000/svg" width="1000" height="350" viewBox="0 0 1000 350" role="img" aria-labelledby="title desc">',
    '<title id="title">How far the candidate walks entered the strip</title>',
    f'<desc id="desc">Maximum row in each group of up to {group} sections. Section {peak:,} reached row {row:,}. An exit requires row {exit_row:,} or higher.</desc>',
    '<rect width="1000" height="350" rx="12" fill="#f8fbfc"/>',
    '<g font-family="DejaVu Sans,Arial,sans-serif">',
]

def label(x, y, words, size=15, color=muted, weight=400, anchor="start"):
    svg.append(f'<text x="{x:.2f}" y="{y:.2f}" font-size="{size}" font-weight="{weight}" fill="{color}" text-anchor="{anchor}">{words}</text>')

def line(x, y, u, v, color=rule, width=1):
    svg.append(f'<path d="M{x:.2f} {y:.2f} L{u:.2f} {v:.2f}" stroke="{color}" stroke-width="{width}"/>')

def x(i):
    return 94 + 857*i/N

def y(r):
    return 270 - 185*r/exit_row

label(28, 35, "How far the candidate walks entered the strip", 22, ink, 700)
label(951, 35, f"{N:,} sections", 16, green, 700, "end")
for tick in (0, 3000, 6000, 9000, exit_row):
    color = red if tick == exit_row else muted
    line(x(0), y(tick), x(N), y(tick), red if tick == exit_row else rule, 1.5 if tick == exit_row else 1)
    label(83, y(tick)+5, f"{tick:,}", 15, color, anchor="end")
label(x(N), y(exit_row)-9, "First possible exit row", 15, red, 700, "end")
for j in range(0, N, group):
    end = min(N, j+group)
    hi = max(data[i][0] for i in range(j, end))
    svg.append(f'<rect x="{x(j):.2f}" y="{y(hi):.2f}" width="{x(end)-x(j)-0.6:.2f}" height="{y(0)-y(hi):.2f}" fill="{green}"/>')
px = x((peak//group + 0.5)*group)
line(px, y(row)-3, px+17, y(row)-30, green, 2)
label(px+23, y(row)-29, f"Peak row {row:,} in section {peak:,}", 16, green, 700)
for i in (0, 15000, 30000, 45000, N-1):
    label(x(i), 294, f"{i:,}", anchor="middle")
label(522, 330, f"Section index  ·  Each bar shows the maximum for up to {group} consecutive sections", 15, ink, anchor="middle")
svg.extend(("</g>", "</svg>"))
(DIR / "rows.svg").write_text("\n".join(svg)+"\n", encoding="utf-8")
