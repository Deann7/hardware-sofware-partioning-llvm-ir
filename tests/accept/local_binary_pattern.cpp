void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    int c = input[y][x]; int s = 0; s |= (input[y-1][x-1] >= c) << 0; s |= (input[y-1][x+0] >= c) << 1; s |= (input[y-1][x+1] >= c) << 2; s |= (input[y+0][x-1] >= c) << 3; s |= (input[y+0][x+1] >= c) << 4; s |= (input[y+1][x-1] >= c) << 5; s |= (input[y+1][x+0] >= c) << 6; s |= (input[y+1][x+1] >= c) << 7; output[y][x] = s;
  }
}
