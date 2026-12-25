// Vitis Vision (xf::cv, v2023.2_rel) Sobel, streaming, 64x64 8-bit grayscale, Zynq-7020 at 100 MHz.
// Output is |gx|+|gy| clamped to 255 with a zero border, the same function as sobel_codesign_filter.
// The vendor Sobel returns the signed gradients (XF_16SC1); the magnitude stage below is ours and is included in the cost.
#include "ap_int.h"
#include "hls_stream.h"
#include "common/xf_common.hpp"
#include "common/xf_utility.hpp"
#include "common/xf_infra.hpp"
#include "imgproc/xf_sobel.hpp"

#define HEIGHT 64
#define WIDTH 64
#define NPPC XF_NPPC1

typedef ap_axiu<8, 1, 1, 1> pix_t;

static void magnitude(xf::cv::Mat<XF_16SC1, HEIGHT, WIDTH, NPPC>& gx,
                      xf::cv::Mat<XF_16SC1, HEIGHT, WIDTH, NPPC>& gy,
                      xf::cv::Mat<XF_8UC1, HEIGHT, WIDTH, NPPC>& dst) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
#pragma HLS PIPELINE II = 1
            int idx = i * WIDTH + j;
            ap_int<16> a = gx.read(idx);
            ap_int<16> b = gy.read(idx);
            int ax = a < 0 ? -(int)a : (int)a;
            int ay = b < 0 ? -(int)b : (int)b;
            int m = ax + ay;
            unsigned char o = 0;
            if (!(i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1)) {
                o = m > 255 ? 255 : m;
            }
            dst.write(idx, o);
        }
    }
}

void sobel_stream_top(hls::stream<pix_t>& in, hls::stream<pix_t>& out) {
#pragma HLS INTERFACE axis port = in
#pragma HLS INTERFACE axis port = out
#pragma HLS INTERFACE ap_ctrl_none port = return
#pragma HLS DATAFLOW
    xf::cv::Mat<XF_8UC1, HEIGHT, WIDTH, NPPC> src(HEIGHT, WIDTH);
    xf::cv::Mat<XF_16SC1, HEIGHT, WIDTH, NPPC> gx(HEIGHT, WIDTH);
    xf::cv::Mat<XF_16SC1, HEIGHT, WIDTH, NPPC> gy(HEIGHT, WIDTH);
    xf::cv::Mat<XF_8UC1, HEIGHT, WIDTH, NPPC> dst(HEIGHT, WIDTH);

    xf::cv::AXIvideo2xfMat(in, src);
    xf::cv::Sobel<XF_BORDER_CONSTANT, XF_FILTER_3X3, XF_8UC1, XF_16SC1, HEIGHT, WIDTH, NPPC>(src, gx, gy);
    magnitude(gx, gy, dst);
    xf::cv::xfMat2AXIvideo(dst, out);
}
