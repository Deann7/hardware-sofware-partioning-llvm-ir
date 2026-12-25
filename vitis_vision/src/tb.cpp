// Testbench for the Vitis Vision streaming kernels. Build with -DUSE_SOBEL or -DUSE_GAUSS3.
// Golden models are the software functions of the old study (kernels/sobel/ref.cpp, kernels/gauss/ref.cpp), copied here unchanged.
// For the Gaussian, a second golden with round-to-nearest, (acc+8)>>4, is also reported, because the vendor
// filter scales its 8-bit weights by 256 and rounds, while the reference truncates with >>4.
#include <cstdio>
#include <cstdlib>
#include <hls_stream.h>
#include <ap_axi_sdata.h>

#if defined(USE_SOBEL)
void sobel_stream_top(hls::stream<ap_axiu<8, 1, 1, 1> >& in, hls::stream<ap_axiu<8, 1, 1, 1> >& out);
#define DUT sobel_stream_top
#define NAME "sobel_vision"
#elif defined(USE_GAUSS3)
void gauss3_stream_top(hls::stream<ap_axiu<8, 1, 1, 1> >& in, hls::stream<ap_axiu<8, 1, 1, 1> >& out);
#define DUT gauss3_stream_top
#define NAME "gauss3_vision"
#elif defined(USE_GAUSS3FIX)
void gauss3fix_stream_top(hls::stream<ap_axiu<8, 1, 1, 1> >& in, hls::stream<ap_axiu<8, 1, 1, 1> >& out);
#define DUT gauss3fix_stream_top
#define NAME "gauss3fix_vision"
#else
#error "define USE_SOBEL, USE_GAUSS3 or USE_GAUSS3FIX"
#endif

#define H 64
#define W 64

static void ref_sobel(unsigned char input[H][W], unsigned char output[H][W]) {
    int gx_mask[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int gy_mask[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            if (y == 0 || y == H - 1 || x == 0 || x == W - 1) {
                output[y][x] = 0;
            } else {
                int gx = 0, gy = 0;
                for (int j = -1; j <= 1; j++)
                    for (int i = -1; i <= 1; i++) {
                        int pixel = input[y + j][x + i];
                        gx += pixel * gx_mask[j + 1][i + 1];
                        gy += pixel * gy_mask[j + 1][i + 1];
                    }
                int abs_gx = (gx < 0) ? -gx : gx;
                int abs_gy = (gy < 0) ? -gy : gy;
                int magnitude = abs_gx + abs_gy;
                output[y][x] = magnitude > 255 ? 255 : (unsigned char)magnitude;
            }
        }
}

// round_mode = 0: as in kernels/gauss/ref.cpp (acc >> 4); round_mode = 1: round to nearest ((acc + 8) >> 4)
static void ref_gauss3(unsigned char input[H][W], unsigned char output[H][W], int round_mode) {
    int mask[3][3] = {{1, 2, 1}, {2, 4, 2}, {1, 2, 1}};
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            if (y == 0 || y == H - 1 || x == 0 || x == W - 1) {
                output[y][x] = 0;
            } else {
                int acc = 0;
                for (int j = -1; j <= 1; j++)
                    for (int i = -1; i <= 1; i++)
                        acc += input[y + j][x + i] * mask[j + 1][i + 1];
                output[y][x] = (unsigned char)(round_mode ? ((acc + 8) >> 4) : (acc >> 4));
            }
        }
}

int main() {
    int mismatches = 0, pixels = 0, frames = 0;
    int in_mis = 0, in_pix = 0, in_maxdiff = 0, in_gt1 = 0;
    int rn_mis = 0, rn_pix = 0, rn_mismatch_all = 0;
    srand(12345);
    for (int t = 0; t < 8; t++) {
        unsigned char img[H][W], gold[H][W], gold_r[H][W];
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                if (t == 0) img[y][x] = (unsigned char)((x * 4 + y) & 255);      // ramp
                else if (t == 1) img[y][x] = ((x / 4 + y / 4) & 1) ? 255 : 0;    // checkerboard
                else img[y][x] = (unsigned char)(rand() & 255);                  // random
            }
#if defined(USE_SOBEL)
        ref_sobel(img, gold);
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) gold_r[y][x] = gold[y][x];
#else
        ref_gauss3(img, gold, 0);
        ref_gauss3(img, gold_r, 1);
#endif
        hls::stream<ap_axiu<8, 1, 1, 1> > si, so;
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                ap_axiu<8, 1, 1, 1> p;
                p.data = img[y][x];
                p.keep = -1;
                p.strb = -1;
                p.user = (y == 0 && x == 0);
                p.last = (x == W - 1);
                si.write(p);
            }
        DUT(si, so);
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                ap_axiu<8, 1, 1, 1> p = so.read();
                unsigned char v = (unsigned char)p.data.to_uint();
                bool interior = (y > 0 && y < H - 1 && x > 0 && x < W - 1);
                if (interior) {
                    int d = (int)v - (int)gold[y][x];
                    if (d < 0) d = -d;
                    in_pix++;
                    if (d > in_maxdiff) in_maxdiff = d;
                    if (d > 1) in_gt1++;
                    if (d != 0) in_mis++;
                    rn_pix++;
                    if (v != gold_r[y][x]) rn_mis++;
                }
                if (v != gold[y][x]) {
                    if (mismatches < 10)
                        printf("  mismatch frame %d at (%d,%d): got %d want %d\n", t, y, x, v, gold[y][x]);
                    mismatches++;
                }
                if (v != gold_r[y][x]) rn_mismatch_all++;
                pixels++;
            }
        frames++;
        if (!so.empty()) printf("  frame %d: output stream not empty\n", t);
    }
    printf("TB %s: %d frames, %d pixels, %d mismatches (vs reference as written)\n", NAME, frames, pixels, mismatches);
    printf("TB %s interior: %d pixels, %d differ, max abs diff %d, %d differ by more than 1\n", NAME, in_pix, in_mis, in_maxdiff, in_gt1);
    printf("TB %s vs round-to-nearest golden: interior %d of %d differ; all pixels incl. border %d of %d differ\n",
           NAME, rn_mis, rn_pix, rn_mismatch_all, pixels);
    // Sobel must match everywhere. The vendor Gaussian's border pixels are not zero, so it is judged on the interior only.
#if defined(USE_SOBEL)
    return mismatches ? 1 : 0;
#else
    return rn_mis ? 1 : 0;
#endif
}
