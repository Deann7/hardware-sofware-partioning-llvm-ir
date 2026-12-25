"""Collects hls/reports_rev/* into results/revision.csv (post-route resources and period, co-simulated cycles per image)."""
import csv, glob, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = ROOT + '/hls/reports_rev/'
S4 = {r['kernel'] + '_' + r['variant']: r for r in csv.DictReader(open(ROOT + '/results/summary.csv'))}
rows = []
for d in sorted(os.listdir(R)):
    f = R + d + '/export_impl.rpt'
    if not os.path.exists(f): continue
    t = open(f, errors='ignore').read(); g = lambda p: (re.search(p, t) or [None, ''])[1]
    m = re.match(r'(sobel|gauss|median|conv5)_(gen_stream|gen|stream)_(\w+)$', d); k, v, tag = m.groups()
    r = dict(design=d, kernel=k, variant=v, tag=tag, LUT=g(r'LUT:\s+(\d+)'), FF=g(r'FF:\s+(\d+)'), DSP=g(r'DSP:\s+(\d+)'),
             BRAM=g(r'BRAM:\s+(\d+)'), SRL=g(r'SRL:\s+(\d+)'), target_ns=g(r'Place & Route target clock:\s+([\d.]+)'), period_ns=g(r'CP achieved post-implementation:\s+([\d.]+)') or g(r'Post-Route\s*\|\s*([\d.]+)'))
    r['timing_met'] = 'yes' if float(r['period_ns']) <= {'200MHz': 5, '150MHz': 6.667}.get(tag, 10) else 'NO'
    c = [x for x in glob.glob(R + d + '/*_cosim.rpt')]
    if c:
        l = [x.strip() for x in next(x for x in open(c[0]) if 'Verilog|' in x).split('|')]
        r.update(cosim=l[2], lat_avg=l[4], total=l[9])
    log = open(ROOT + '/hls/logs_rev/%s.log' % d, errors='ignore').read()
    r['bit_exact'] = 'yes' if 'TEST PASSED' in log and 'TEST FAILED' not in log else 'NO'
    s = S4.get(k + '_' + v)
    if tag in ('stall', 'repeat'): r['same_as_first_build'] = 'yes' if s and (s['impl_LUT'], s['impl_FF'], s['impl_DSP'], s['post_route_ns']) == (r['LUT'], r['FF'], r['DSP'], r['period_ns']) else 'NO'
    rows.append(r)
keys = ['design', 'kernel', 'variant', 'tag', 'LUT', 'FF', 'DSP', 'BRAM', 'SRL', 'target_ns', 'period_ns', 'timing_met', 'cosim', 'lat_avg', 'total', 'bit_exact', 'same_as_first_build']
with open(ROOT + '/results/revision.csv', 'w', newline='') as f:
    w = csv.DictWriter(f, keys, restval=''); w.writeheader(); w.writerows(rows)
for r in rows: print(','.join(str(r.get(k, '')) for k in keys[:1] + keys[4:]))
