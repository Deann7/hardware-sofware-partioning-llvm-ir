void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    int gx = (3) * input[y-1][x-1] + (-3) * input[y-1][x+1] + (10) * input[y+0][x-1] + (-10) * input[y+0][x+1] + (3) * input[y+1][x-1] + (-3) * input[y+1][x+1]; int gy = (3) * input[y-1][x-1] + (10) * input[y-1][x+0] + (3) * input[y-1][x+1] + (-3) * input[y+1][x-1] + (-10) * input[y+1][x+0] + (-3) * input[y+1][x+1]; int s = ((gx<0?-gx:gx) + (gy<0?-gy:gy)) >> 4; output[y][x] = s < 0 ? 0 : s > 255 ? 255 : s;
  }
}
