"""Writes the test kernels: tests/reject/*.cpp must be refused by the pass, tests/accept/*.cpp must be partitioned bit-exactly."""
import os, random
HERE = os.path.dirname(os.path.abspath(__file__))
SIG = 'unsigned char input[64][64], unsigned char output[64][64]'
LOOP = 'for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++)'
def border(r): return 'if (y < %d || y >= %d || x < %d || x >= %d) { output[y][x] = 0; continue; }' % (r, 64 - r, r, 64 - r)
def write(d, name, code):
    os.makedirs(os.path.join(HERE, d), exist_ok=True)
    open(os.path.join(HERE, d, name + '.cpp'), 'w', newline='\n').write(code + '\n')
def k(body, sig=SIG, r=1, pre=''): return '%svoid f(%s) {\n  %s {\n    %s\n    %s\n  }\n}' % (pre, sig, LOOP, border(r) if r else '', body)
AVG = '(input[y][x-1] + input[y][x+1]) >> 1'
rej = {
 'multiple_stores_two_outputs': k('int s = input[y][x-1] + input[y][x+1]; output[y][x] = s >> 1; out2[y][x] = s >> 2;', SIG + ', unsigned char out2[64][64]'),
 'multiple_stores_output_and_flag': k('int s = input[y][x-1] + input[y][x+1]; output[y][x] = s >> 1; if (s > 300) *flag = 1;', SIG + ', int *flag'),
 'variable_offset': k('output[y][x] = (input[y][x-1] + input[y][x+d]) >> 1;', SIG + ', int d'),
 'variable_offset_per_row': k('output[y][x] = (input[y][x-1] + input[y][x + (y & 1)]) >> 1;'),
 'alias_in_place': 'void f(unsigned char output[64][64]) {\n  %s {\n    %s\n    output[y][x] = (output[y][x-1] + output[y][x+1]) >> 1;\n  }\n}' % (LOOP, border(1)),
 'alias_two_inputs': k('int s = input[y][x-1] - in2[y][x-1]; output[y][x] = s < 0 ? -s : s;', SIG + ', unsigned char in2[64][64]'),
 'gather_lookup_table': k('output[y][x] = lut[input[y][x]];', SIG + ', unsigned char lut[256]'),
 'gather_data_dependent_position': k('output[y][x] = input[y][input[y][x] & 63];'),
 'histogram': 'void f(unsigned char input[64][64], int h[256]) { %s h[input[y][x]]++; }' % LOOP,
 'nonsquare_1x3_border_columns_only': 'void f(%s) { %s { if (x < 1 || x >= 63) { output[y][x] = 0; continue; } output[y][x] = (input[y][x-1] + 2*input[y][x] + input[y][x+1]) >> 2; } }' % (SIG, LOOP),
 'nonsquare_3x5_border_1x2': 'void f(%s) { %s { if (y < 1 || y >= 63 || x < 2 || x >= 62) { output[y][x] = 0; continue; } output[y][x] = (input[y-1][x-2] + input[y+1][x+2]) >> 1; } }' % (SIG, LOOP),
 'border_wider_than_radius': k('output[y][x] = %s;' % AVG, r=3),
 'border_replicated': 'void f(%s) { %s { if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = input[y][x]; continue; } output[y][x] = %s; } }' % (SIG, LOOP, AVG),
 'border_nonzero_constant': 'void f(%s) { %s { if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 7; continue; } output[y][x] = %s; } }' % (SIG, LOOP, AVG),
 'border_not_written': 'void f(%s) { for (int y = 1; y < 63; y++) for (int x = 1; x < 63; x++) output[y][x] = %s; }' % (SIG, AVG),
 'pixels_16bit': k('output[y][x] = (input[y][x-1] + input[y][x+1]) >> 9;', 'unsigned short input[64][64], unsigned char output[64][64]'),
 'output_16bit': k('output[y][x] = input[y][x-1] * input[y][x+1];', 'unsigned char input[64][64], unsigned short output[64][64]'),
 'floating_point': k('output[y][x] = (unsigned char)(0.3f * input[y][x-1] + 0.7f * input[y][x+1]);'),
 'scalar_parameter': k('output[y][x] = (input[y][x-1] + input[y][x+1]) > t ? 255 : 0;', SIG + ', int t'),
 'coordinate_in_datapath': k('output[y][x] = (input[y][x-1] + x) & 255;'),
 'external_call': k('output[y][x] = g(input[y][x-1]);', pre='int g(int);\n'),
 'recursive_state': 'void f(%s) { int acc = 0; %s { %s acc = (acc + input[y][x]) & 255; output[y][x] = acc; } }' % (SIG, LOOP, border(1)),
 'subsampled_output': 'void f(%s) { for (int y = 0; y < 64; y += 2) for (int x = 0; x < 64; x += 2) { if (y < 2 || y >= 62 || x < 2 || x >= 62) { output[y][x] = 0; continue; } output[y][x] = %s; } }' % (SIG, AVG),
 'larger_image_than_configured': k('output[y][x] = %s;' % AVG).replace('64', '128').replace('63', '127'),
}
P = lambda dy, dx: 'input[y%+d][x%+d]' % (dy, dx)
def conv(m): 
    r = len(m) // 2
    return ' + '.join('(%d) * %s' % (c, P(j - r, i - r)) for j, row in enumerate(m) for i, c in enumerate(row) if c)
CL = 'output[y][x] = s < 0 ? 0 : s > 255 ? 255 : s;'
W3 = [P(j, i) for j in (-1, 0, 1) for i in (-1, 0, 1)]
acc = {
 'laplacian': k('int s = %s; %s' % (conv([[0,1,0],[1,-4,1],[0,1,0]]), CL)),
 'sharpen': k('int s = %s; %s' % (conv([[0,-1,0],[-1,5,-1],[0,-1,0]]), CL)),
 'emboss_signed_shift': k('int s = ((%s) >> 1) + 128; %s' % (conv([[-2,-1,0],[-1,1,1],[0,1,2]]), CL)),
 'signed_division': k('int s = (%s) / 5 + 100; %s' % (conv([[3,0,-3],[10,0,-10],[3,0,-3]]), CL)),
 'signed_remainder': k('int s = (%s) %% 7; output[y][x] = s < 0 ? -s : s;' % conv([[1,0,-1],[2,0,-2],[1,0,-1]])),
 'scharr': k('int gx = %s; int gy = %s; int s = ((gx<0?-gx:gx) + (gy<0?-gy:gy)) >> 4; %s' % (conv([[3,0,-3],[10,0,-10],[3,0,-3]]), conv([[3,10,3],[0,0,0],[-3,-10,-3]]), CL)),
 'box3_div9': k('output[y][x] = (%s) / 9;' % ' + '.join(W3)),
 'box5_div25': k('output[y][x] = (%s) / 25;' % conv([[1]*5]*5), r=2),
 'erode': k('unsigned char m = 255; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) if (input[y+j][x+i] < m) m = input[y+j][x+i]; output[y][x] = m;'),
 'dilate': k('unsigned char m = 0; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) if (input[y+j][x+i] > m) m = input[y+j][x+i]; output[y][x] = m;'),
 'morph_gradient': k('unsigned char a = 255, b = 0; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { unsigned char p = input[y+j][x+i]; if (p < a) a = p; if (p > b) b = p; } output[y][x] = b - a;'),
 'adaptive_threshold': k('int s = %s; output[y][x] = 9 * input[y][x] > s + 45 ? 255 : 0;' % ' + '.join(W3)),
 'local_binary_pattern': k('int c = input[y][x]; int s = 0; %s output[y][x] = s;' % ' '.join('s |= (%s >= c) << %d;' % (p, b) for b, p in enumerate(w for w in W3 if w != P(0, 0)))),
 'wrapping_uint8': k('unsigned char a = input[y][x-1] + input[y][x+1]; unsigned char b = a * 7; output[y][x] = b - input[y-1][x];'),
 'wrapping_uint32': k('unsigned a = input[y][x-1] * 2654435761u; a ^= a >> 13; a *= input[y+1][x] + 1u; output[y][x] = a >> 24;'),
 'signed_char_pixels': k('signed char a = (signed char)input[y][x-1], b = (signed char)input[y][x+1]; int s = a * b; output[y][x] = (s >> 7) + 128;'),
 'nonsquare_1x3_in_square_border': k('output[y][x] = (input[y][x-1] + 2 * input[y][x] + input[y][x+1]) >> 2;'),
 'asymmetric_window': k('output[y][x] = (input[y-1][x-1] + input[y][x]) >> 1;'),
}
for n, c in rej.items(): write('reject', n, c)
for n, c in acc.items(): write('accept', n, c)

# Random integer kernels: signed/unsigned 8/16/32-bit arithmetic without undefined behaviour in the C source.
def expr(rng, d):
    if d == 0 or rng.random() < 0.12:
        if rng.random() < 0.75: return '(%s)%s' % (rng.choice(['int', 'unsigned', 'signed char', 'short', 'unsigned short', 'unsigned char']), P(rng.randint(-R, R), rng.randint(-R, R)))
        return rng.choice(['%d', '%du', '(short)%d']) % rng.choice([0, 1, 2, 3, 7, 16, 41, 127, 128, 255, 1000, 65535, 2147483647])
    a, b = expr(rng, d - 1), expr(rng, d - 1)
    o = rng.choice(['+', '-', '*', '&', '|', '^', 'sdiv', 'udiv', 'srem', 'urem', 'shl', 'ashr', 'lshr', 'min', 'max', 'umin', 'cmp', 'sel', 'abs', 'cast'])
    if o in '+-*': return '(int)((unsigned)(%s) %s (unsigned)(%s))' % (a, o, b)
    if o in '&|^': return '((%s) %s (%s))' % (a, o, b)
    c = rng.choice([3, 5, 9, 10, 273])
    if o == 'sdiv': return '((int)(%s) / %d)' % (a, c)
    if o == 'udiv': return '((unsigned)(%s) / %du)' % (a, c)
    if o == 'srem': return '((int)(%s) %% %d)' % (a, c)
    if o == 'urem': return '((unsigned)(%s) %% %du)' % (a, c)
    s = rng.randint(1, 12)
    if o == 'shl': return '(int)((unsigned)(%s) << %d)' % (a, s)
    if o == 'ashr': return '((int)(%s) >> %d)' % (a, s)
    if o == 'lshr': return '((unsigned)(%s) >> %d)' % (a, s)
    if o == 'min': return 'mn((int)(%s), (int)(%s))' % (a, b)
    if o == 'max': return 'mx((int)(%s), (int)(%s))' % (a, b)
    if o == 'umin': return '(int)umn((unsigned)(%s), (unsigned)(%s))' % (a, b)
    if o == 'cmp': return '((%s)(%s) %s (%s)(%s))' % ((lambda t: (t, a, rng.choice(['<', '<=', '>', '>=', '==', '!=']), t, b))(rng.choice(['int', 'unsigned'])))
    if o == 'sel': return '(((int)(%s) > (int)(%s)) ? (int)(%s) : (int)(%s))' % (a, b, b, expr(rng, d - 1))
    if o == 'abs': return 'ab((int)(%s))' % a
    return '(%s)(%s)' % (rng.choice(['signed char', 'unsigned char', 'short', 'unsigned short']), a)
PRE = ('static inline int mn(int a, int b) { return a < b ? a : b; }\nstatic inline int mx(int a, int b) { return a > b ? a : b; }\n'
       'static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }\n'
       'static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }\n')
for n in range(200):
    rng = random.Random(1000 + n)
    R = rng.choice([1, 1, 2])
    write('fuzz', 'fuzz_%03d' % n, k('output[y][x] = (unsigned char)(%s);' % ' ^ '.join('(int)(%s)' % expr(rng, 3) for _ in range(2)), r=R, pre=PRE))
print(len(rej), 'reject,', len(acc), 'accept, 200 fuzz')
