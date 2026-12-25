void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 3 || y >= 61 || x < 3 || x >= 61) { output[y][x] = 0; continue; }
    output[y][x] = (input[y][x-1] + input[y][x+1]) >> 1;
  }
}
