"""Runs the revision experiments (sizes, clocks, optional narrowing, repeats) and keeps their reports.

python scripts/run_revision.py [workers] [design ...]   Finished designs are skipped. XILINX_ROOT, HWSW_WORK can be set."""
import glob, os, shutil, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/')
X = os.environ.get('XILINX_ROOT', 'E:/Xilinx'); WORK = os.environ.get('HWSW_WORK', 'E:/hwsw_work')
KS = ['sobel', 'gauss', 'median', 'conv5']; FULL = 'csim+csynth+cosim+impl'
JOBS = []
def add(name, *a): JOBS.append((name,) + a)
for k in ('conv5', 'median'): add(k + '_gen_opt', k, 'kernels_var/%s_opt' % k, 'gen', 64, 64, 10, 3, 0, FULL)
add('conv5_gen_div17', 'conv5', 'kernels_var/conv5_div17', 'gen', 64, 64, 10, 3, 0, FULL) # hand edit: only the dividend narrowed to 17 bits
for k in KS: add(k + '_gen_stream_1920x1080', k, 'kernels_var/%s_1920x1080' % k, 'gen_stream', 1920, 1080, 10, 1, 0, FULL)
for k in KS: add(k + '_gen_stream_512x512', k, 'kernels_var/%s_512x512' % k, 'gen_stream', 512, 512, 10, 1, 0, FULL)
for k in KS: add(k + '_gen_stream_200MHz', k, 'kernels/' + k, 'gen_stream', 64, 64, 5, 3, 0, FULL)
for k in KS: # repeat of the original streaming designs, with random stalls in co-simulation
    add(k + '_gen_stream_stall', k, 'kernels/' + k, 'gen_stream', 64, 64, 10, 3, 1, FULL)
for k in KS: add(k + '_stream_1920x1080', k, 'kernels_var/%s_1920x1080' % k, 'stream', 1920, 1080, 10, 1, 0, 'csim+csynth+impl')
for k in KS: add(k + '_gen_stream_opt', k, 'kernels_var/%s_opt' % k, 'gen_stream', 64, 64, 10, 3, 0, FULL)
for k in ('sobel', 'gauss'): add(k + '_gen_opt', k, 'kernels_var/%s_opt' % k, 'gen', 64, 64, 10, 3, 0, FULL)
if sys.argv[2:]: JOBS = [j for j in JOBS if j[0] in sys.argv[2:]]
def run(j):
    name = j[0]; rep = '%s/hls/reports_rev/%s' % (ROOT, name)
    if os.path.exists(rep + '/export_impl.rpt'): return
    tmp = WORK + '/tmp_' + name; os.makedirs(tmp, exist_ok=True); os.makedirs(ROOT + '/hls/logs_rev', exist_ok=True)
    env = dict(os.environ, TEMP=tmp.replace('/', '\\'), TMP=tmp.replace('/', '\\')); t = time.time()
    cmd = 'call "%s/Vivado/2023.2/settings64.bat" && call "%s/Vitis_HLS/2023.2/settings64.bat" && vitis_hls -f %s/hls/run_rev.tcl -tclargs %s %s' % (X, X, ROOT, ROOT, ' '.join(map(str, j)))
    with open('%s/hls/logs_rev/%s.log' % (ROOT, name), 'w') as f: subprocess.run(cmd, shell=True, cwd=WORK, env=env, stdout=f, stderr=subprocess.STDOUT)
    os.makedirs(rep, exist_ok=True); s = '%s/%s/solution1' % (WORK, name)
    for g in ('syn/report/csynth.rpt', 'syn/report/*_csynth.rpt', 'sim/report/*_cosim.rpt', 'impl/report/verilog/export_impl.rpt', 'impl/report/verilog/*utilization*', 'impl/report/verilog/*timing*'):
        for q in glob.glob(s + '/' + g): shutil.copy(q, rep)
    shutil.rmtree(tmp, ignore_errors=True)
    print('%s %s %.0f s %s' % (time.strftime('%H:%M'), name, time.time() - t, 'ok' if os.path.exists(rep + '/export_impl.rpt') else 'FAILED'), flush=True)
os.makedirs(WORK, exist_ok=True)
with ThreadPoolExecutor(int(sys.argv[1]) if len(sys.argv) > 1 else 2) as ex: list(ex.map(run, JOBS))
print('ALL DONE')
