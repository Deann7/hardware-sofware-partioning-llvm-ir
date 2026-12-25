// Vitis Vision 3x3 Gaussian core with FIXED coefficients (64,128,64)/256, i.e. the binomial 1-2-1 mask of gauss_filter.
// Same xfGaussianFilter3x3 datapath that GaussianBlur calls, but the weights are a constant instead of being
// computed from sigma inside the kernel (that computation adds float IP cores and ~20 DSPs to GaussianBlur).
#include "ap_int.h"
#include "hls_stream.h"
#include "common/xf_common.hpp"
#include "common/xf_utility.hpp"
#include "common/xf_infra.hpp"
#include "imgproc/xf_gaussian_filter.hpp"

#define HEIGHT 64
#define WIDTH 64
#define NPPC XF_NPPC1

typedef ap_axiu<8, 1, 1, 1> pix_t;

void gauss3fix_stream_top(hls::stream<pix_t>& in, hls::stream<pix_t>& out) {
#pragma HLS INTERFACE axis port = in
#pragma HLS INTERFACE axis port = out
#pragma HLS INTERFACE ap_ctrl_none port = return
#pragma HLS DATAFLOW
    xf::cv::Mat<XF_8UC1, HEIGHT, WIDTH, NPPC> src(HEIGHT, WIDTH);
    xf::cv::Mat<XF_8UC1, HEIGHT, WIDTH, NPPC> dst(HEIGHT, WIDTH);
    unsigned char weights[3] = {64, 128, 64};
#pragma HLS ARRAY_PARTITION variable = weights complete dim = 1

    xf::cv::AXIvideo2xfMat(in, src);
    xf::cv::xfGaussianFilter3x3<XF_8UC1, HEIGHT, WIDTH, XF_CHANNELS(XF_8UC1, NPPC), XF_DEPTH(XF_8UC1, NPPC), NPPC,
                                _XFCVDEPTH_DEFAULT, _XFCVDEPTH_DEFAULT, XF_WORDWIDTH(XF_8UC1, NPPC),
                                (WIDTH >> XF_BITSHIFT(NPPC))>(src, dst, HEIGHT, WIDTH, weights);
    xf::cv::xfMat2AXIvideo(dst, out);
}
