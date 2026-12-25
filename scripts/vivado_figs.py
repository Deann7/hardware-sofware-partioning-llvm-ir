# Figures from Vivado data: post-route floorplans (results/placement/*.csv, written by
# scripts/vivado_placement.tcl) and the RTL schematic exported by scripts/vivado_schematic.tcl.
import csv
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import pymupdf
from PIL import Image, ImageChops, ImageDraw, ImageFont

plt.rcParams.update({'font.family': 'Times New Roman', 'font.size': 9})
OUT = 'results/figs/'
P = 'results/placement/'

sites = {r['site']: r for r in csv.DictReader(open(P + 'device_sites.csv'))}
slices = [(int(r['rpm_x']), int(r['rpm_y'])) for r in sites.values() if r['type'].startswith('SLICE')]
dsps = [(int(r['rpm_x']), int(r['rpm_y'])) for r in sites.values() if r['type'].startswith('DSP')]


def used(design):
    locs = {r['site'] for r in csv.DictReader(open(P + design + '.csv'))}
    s = [(int(sites[l]['rpm_x']), int(sites[l]['rpm_y'])) for l in locs if l.startswith('SLICE')]
    d = [(int(sites[l]['rpm_x']), int(sites[l]['rpm_y'])) for l in locs if l.startswith('DSP')]
    return s, d


# Fig. 4: post-route floorplans on the xc7z020 programmable logic
panels = [('sobel_gen', '(a) Sobel gen'), ('sobel_manual', '(b) Sobel manual'),
          ('sobel_gen_stream', '(c) Sobel gen_stream'), ('sobel_mono_pipe', '(d) Sobel mono_pipe'),
          ('conv5_gen', '(e) Gaussian 5×5 gen')]
fig, axs = plt.subplots(1, len(panels), figsize=(6.3, 2.7))  # printed width 16 cm
for ax, (d, title) in zip(axs, panels):
    s, dp = used(d)
    ax.scatter(*zip(*slices), s=0.15, c='#d9d9d9', marker='s', linewidths=0)
    ax.scatter(*zip(*dsps), s=0.6, c='#a6a6a6', marker='s', linewidths=0)
    ax.scatter(*zip(*s), s=0.6, c='black', marker='s', linewidths=0)
    if dp:
        ax.scatter(*zip(*dp), s=6, facecolors='none', edgecolors='black', marker='o', linewidths=0.6)
    ax.set_xlim(10, 298); ax.set_ylim(-4, 302); ax.set_aspect('equal')
    ax.set_xticks([]); ax.set_yticks([])
    for sp in ax.spines.values(): sp.set_linewidth(0.5)
    ax.set_title(title, fontsize=8)
    ax.set_xlabel('%d slices%s' % (len(s), ', %d DSP' % len(dp) if dp else ''), fontsize=8)
fig.tight_layout(w_pad=0.4)
fig.savefig(OUT + 'fig4_floorplan.png', dpi=300, bbox_inches='tight'); plt.close(fig)

# Fig. 5: Vivado RTL schematic of the pass-generated Sobel kernel, split into two rows
pg = pymupdf.open('results/vivado/sobel_gen_rtl.pdf')[0]
pix = pg.get_pixmap(matrix=pymupdf.Matrix(600 / 72, 600 / 72).prerotate(90))
im = Image.frombytes('RGB', (pix.width, pix.height), pix.samples)
box = ImageChops.difference(im, Image.new('RGB', im.size, 'white')).getbbox()
im = im.crop((box[0] - 30, box[1] - 30, box[2] + 30, box[3] + 30))
# Cut at the emptiest column near the middle so no symbol is split.
gray = im.convert('L')
w, h = im.size
ink = [sum(1 for y in range(0, h, 2) if gray.getpixel((x, y)) < 200) for x in range(int(w * 0.42), int(w * 0.58))]
cut = int(w * 0.42) + ink.index(min(ink))
def tight(part):
    b = ImageChops.difference(part, Image.new('RGB', part.size, 'white')).getbbox()
    return part.crop((max(b[0] - 20, 0), max(b[1] - 20, 0), b[2] + 20, b[3] + 20))
left, right = tight(im.crop((0, 0, cut, h))), tight(im.crop((cut, 0, w, h)))
# Stack the halves with (a)/(b) labels in Times New Roman.
font = ImageFont.truetype('C:/Windows/Fonts/times.ttf', 110)
pad, gap = 230, 60
fig = Image.new('RGB', (pad + max(left.width, right.width), left.height + gap + right.height), 'white')
y = 0
for part, lab in ((left, '(a)'), (right, '(b)')):
    fig.paste(part, (pad, y))
    ImageDraw.Draw(fig).text((20, y + part.height // 2 - 60), lab, fill='black', font=font)
    y += part.height + gap
fig.save(OUT + 'fig5_rtl_schematic.png', dpi=(600, 600))
print('saved fig4_floorplan.png, fig5_rtl_schematic.png')
