// Testbench of the revision runs: streaming designs with any image size (-DNW, -DNH, -DNIMG) against the C reference.
#include <cstdio>
#include "kcfg.h"
#include "hls_stream.h"
#include "ap_axi_sdata.h"
namespace golden {
#include "ref.cpp"
}
typedef ap_axiu<8, 0, 0, 0> axis8_t;
void K_STREAM(hls::stream<axis8_t> &in, hls::stream<axis8_t> &out);
static unsigned char in[NH][NW], ref[NH][NW];
int main() {
    int errors = 0;
    for (int id = 0; id < NIMG; id++) {
        unsigned int s = 12345u + 7919u * id;
        hls::stream<axis8_t> si, so;
        for (int y = 0; y < NH; y++)
            for (int x = 0; x < NW; x++) {
                s = s * 1103515245u + 12345u;
                unsigned char noise = (s >> 16) & 0xff;
                in[y][x] = id == 0 ? noise : id == 1 ? (unsigned char)(x * 4 + y * 2) : (((x / 8) + (y / 8)) & 1) ? 230 : (noise & 0x1f);
                axis8_t p;
                p.data = in[y][x]; p.keep = 1; p.strb = 1; p.last = (y == NH - 1 && x == NW - 1);
                si.write(p);
            }
        golden::K_REF(in, ref);
        K_STREAM(si, so);
        int e = 0;
        for (int y = 0; y < NH; y++)
            for (int x = 0; x < NW; x++) {
                axis8_t o = so.read();
                e += o.data != ref[y][x] || o.last != (y == NH - 1 && x == NW - 1);
            }
        printf("image %d: %d mismatches\n", id, e);
        errors += e;
    }
    printf(errors ? "TEST FAILED\n" : "TEST PASSED (bit-exact vs software reference)\n");
    return errors ? 1 : 0;
}
