# Figure 2 of the revised manuscript: post-route LUT and FF, and time per 64x64 image. Drawn at the printed width.
import csv, sys
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family': 'Times New Roman', 'font.size': 8})
K = ['sobel', 'gauss', 'median', 'conv5']; KN = ['Sobel\n3×3', 'Gaussian\n3×3', 'Median\n3×3', 'Gaussian\n5×5']
S = {(r['kernel'], r['variant']): r for r in csv.DictReader(open('results/summary.csv'))}
E = {(r['kernel'], r['variant']): r['us_per_image_100MHz'] for r in csv.DictReader(open('results/e2e.csv'))}
V = [('gen', 'Pass-generated, per window', '#000000', ''), ('manual', 'Manual, per window', '#6e6e6e', ''),
     ('gen_stream', 'Pass-generated, streaming', '#ffffff', ''), ('mono_pipe', 'Monolithic, pipelined', '#bdbdbd', '')]
fig, ax = plt.subplots(1, 3, figsize=(6.3, 2.05), gridspec_kw={'width_ratios': [1, 1, 1.25]})
for a, key, t in ((ax[0], 'impl_LUT', '(a) Post-route LUT'), (ax[1], 'impl_FF', '(b) Post-route FF')):
    for i, (v, lab, c, h) in enumerate(V):
        a.bar([j + (i - 1.5) * .2 for j in range(4)], [int(S[(k, v)][key]) for k in K], .2, color=c, edgecolor='black', lw=.5, label=lab)
    a.set_title(t, fontsize=8)
a = ax[2]
lo, hi = zip(*[map(float, E[(k, 'cpu_armO3')].split('-')) for k in K])
for i, (v, lab, c, h) in enumerate(V):
    a.bar([j + (i - 1) * .16 for j in range(4)], [float(E[(k, v)]) for k in K], .16, color=c, edgecolor='black', lw=.5)
x = [j - 2 * .16 for j in range(4)]
a.bar(x, hi, .16, color='#e0e0e0', edgecolor='black', hatch='////', lw=.5, label='ARM -O3 (modeled, CPI 2; whisker: CPI 1)')
a.errorbar(x, hi, yerr=[[h - l for h, l in zip(hi, lo)], [0] * 4], fmt='none', ecolor='black', capsize=1.5, lw=.6)
a.set_yscale('log'); a.set_ylim(10, 2e4); a.set_title('(c) Time per 64×64 image (µs, log scale)', fontsize=8)
for a in ax:
    a.set_xticks(range(4)); a.set_xticklabels(KN, fontsize=7); a.tick_params(axis='y', labelsize=7); a.grid(axis='y', lw=.3); a.set_axisbelow(True)
h1, l1 = ax[0].get_legend_handles_labels(); h2, l2 = ax[2].get_legend_handles_labels()
fig.legend(h1 + h2, l1 + l2, fontsize=7, frameon=False, ncol=3, loc='upper center', bbox_to_anchor=(.5, 1.13), columnspacing=1.2)
fig.tight_layout(w_pad=.8); fig.savefig('results/figs/fig2_results.png', dpi=300, bbox_inches='tight', pad_inches=.02)
