# Collects the Vitis Vision results from the HLS and Vivado reports into results_vitis.csv.
# Run: python -I extract_vitis.py
import csv, os, re
HERE = os.path.dirname(os.path.abspath(__file__))
RUNS = [('sobel', 'prj_sobel', 'sobel_stream_top', 'Sobel (xf::cv::Sobel + magnitude stage)'),
        ('gauss3fix', 'prj_gauss3fix', 'gauss3fix_stream_top', 'Gaussian 3x3, fixed coefficients (xfGaussianFilter3x3)'),
        ('gauss3', 'prj_gauss3', 'gauss3_stream_top', 'Gaussian 3x3, GaussianBlur (weights from sigma)')]
rows = []
for key, prj, top, label in RUNS:
    base = os.path.join(HERE, 'hls', prj, 'solution1')
    rpt = open(os.path.join(base, 'impl', 'report', 'verilog', 'export_impl.rpt'), encoding='utf-8', errors='ignore').read()
    res = {k: int(re.search(k + r':\s+(\d+)', rpt).group(1)) for k in ('LUT', 'FF', 'DSP', 'BRAM')}
    res['post_route_ns'] = float(re.search(r'Post-Route\s*\|\s*([\d.]+)', rpt).group(1))
    cosim = open(os.path.join(base, 'sim', 'report', top + '_cosim.rpt'), encoding='utf-8', errors='ignore').read()
    verilog = [l for l in cosim.splitlines() if re.match(r'\|\s+Verilog\|', l)][0]
    total = int(verilog.split('|')[-2].strip())
    frames = 8  # testbench frames (tb.cpp)
    lut_core = None
    for l in rpt.splitlines():
        m = re.match(r'\|\s+(xFSobelFilter3x3|Sobel_0_3|xfGaussianFilter3x3|GaussianBlur)[^|]*\|\s*(\d+)\s*\|\s*(\d+)', l)
        if m and lut_core is None:
            lut_core = int(m.group(2))
    rows.append({'design': key, 'label': label, 'LUT': res['LUT'], 'FF': res['FF'], 'DSP': res['DSP'],
                 'BRAM': res['BRAM'], 'post_route_ns': res['post_route_ns'], 'cosim_total_cycles': total,
                 'frames': frames, 'cycles_per_image': round(total / frames, 1),
                 'us_per_image_100MHz': round(total / frames / 100.0, 2),
                 'Mpixel_per_s': round(4096 / (total / frames / 100.0), 1)})
with open(os.path.join(HERE, 'results_vitis.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
    w.writeheader()
    w.writerows(rows)
for r in rows:
    print(r['design'], r['LUT'], r['FF'], r['DSP'], r['BRAM'], r['post_route_ns'], r['cycles_per_image'],
          r['us_per_image_100MHz'], r['Mpixel_per_s'])
