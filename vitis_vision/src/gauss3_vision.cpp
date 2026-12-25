// Vitis Vision (xf::cv, v2023.2_rel) 3x3 Gaussian, streaming, 64x64 8-bit grayscale.
// sigma = 0.8493 makes the 1-D weights exactly 64,128,64 (/256), i.e. the binomial 1-2-1 mask of gauss_filter.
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

void gauss3_stream_top(hls::stream<pix_t>& in, hls::stream<pix_t>& out) {
#pragma HLS INTERFACE axis port = in
#pragma HLS INTERFACE axis port = out
#pragma HLS INTERFACE ap_ctrl_none port = return
#pragma HLS DATAFLOW
    xf::cv::Mat<XF_8UC1, HEIGHT, WIDTH, NPPC> src(HEIGHT, WIDTH);
    xf::cv::Mat<XF_8UC1, HEIGHT, WIDTH, NPPC> dst(HEIGHT, WIDTH);

    xf::cv::AXIvideo2xfMat(in, src);
    xf::cv::GaussianBlur<XF_FILTER_3X3, XF_BORDER_CONSTANT, XF_8UC1, HEIGHT, WIDTH, NPPC>(src, dst, 0.8493f);
    xf::cv::xfMat2AXIvideo(dst, out);
}
