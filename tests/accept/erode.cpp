void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    unsigned char m = 255; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) if (input[y+j][x+i] < m) m = input[y+j][x+i]; output[y][x] = m;
  }
}
