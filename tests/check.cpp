// Compares the three generated forms with the C reference: rewritten host IR + kernel, driver + kernel, streaming design.
#include <cstdio>
#include <cstdlib>
#include "hw.cpp"
#define N 64
typedef unsigned char img_t[N][N];
#include "driver.inc"
#include "stream.cpp"
namespace golden {
#include SRC
}
void f(unsigned char input[64][64], unsigned char output[64][64]); // rewritten host IR
static unsigned int s = 2463534242u;
static unsigned int rnd() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
static void image(int id, img_t a) {
    unsigned char c = rnd(), d = rnd();
    for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) switch (id < 6 ? id : 6 + id % 6) {
        case 0: a[y][x] = 0; break;
        case 1: a[y][x] = 255; break;
        case 2: a[y][x] = ((x + y) & 1) ? 255 : 0; break;              // extreme checkerboard
        case 3: a[y][x] = (x == 31 && y == 31) ? 255 : 0; break;       // impulse
        case 4: a[y][x] = x < 32 ? 0 : 255; break;                     // step edge
        case 5: a[y][x] = x * 4 + y; break;                            // ramp
        case 6: case 7: a[y][x] = rnd() >> 11; break;                  // uniform noise
        case 8: a[y][x] = (rnd() >> 9) & 1 ? 255 : 0; break;           // binary noise
        case 9: a[y][x] = 120 + ((rnd() >> 9) & 15); break;            // low contrast
        case 10: a[y][x] = ((x / 5 + y / 7) & 1) ? c : d; break;       // random blocks
        default: a[y][x] = (rnd() >> 9) % 20 ? c : rnd() >> 11; break; // sparse noise
    }
}
int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 1000, eh = 0, ed = 0, es = 0;
    static img_t in, ref, a, b, c;
    for (int id = 0; id < n; id++) {
        image(id, in);
        golden::f(in, ref); f(in, a); run_dut(in, b);
        hls::stream<axis8_t> si, so;
        for (int i = 0; i < N * N; i++) { axis8_t p; p.data = in[0][i]; p.keep = 1; p.strb = 1; p.last = i == N * N - 1; si.write(p); }
        STREAM_TOP(si, so);
        for (int i = 0; i < N * N; i++) c[0][i] = so.read().data;
        for (int i = 0; i < N * N; i++) { eh += ref[0][i] != a[0][i]; ed += ref[0][i] != b[0][i]; es += ref[0][i] != c[0][i]; }
    }
    printf("%d,%d,%d,%d\n", n, eh, ed, es);
    return eh || ed || es;
}
