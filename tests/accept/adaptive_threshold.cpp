void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    int s = input[y-1][x-1] + input[y-1][x+0] + input[y-1][x+1] + input[y+0][x-1] + input[y+0][x+0] + input[y+0][x+1] + input[y+1][x-1] + input[y+1][x+0] + input[y+1][x+1]; output[y][x] = 9 * input[y][x] > s + 45 ? 255 : 0;
  }
}
