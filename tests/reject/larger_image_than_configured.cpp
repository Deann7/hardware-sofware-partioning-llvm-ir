void f(unsigned char input[128][128], unsigned char output[128][128]) {
  for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
    if (y < 1 || y >= 127 || x < 1 || x >= 127) { output[y][x] = 0; continue; }
    output[y][x] = (input[y][x-1] + input[y][x+1]) >> 1;
  }
}
