// Hand-written operator in the same template.
#include "op.h"
#define IMG_N 512
#define IMG_H 512
#define STREAM_TOP median_stream
#include "stencil_stream.inc"
