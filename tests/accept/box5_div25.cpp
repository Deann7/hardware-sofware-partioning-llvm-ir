void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 2 || y >= 62 || x < 2 || x >= 62) { output[y][x] = 0; continue; }
    output[y][x] = ((1) * input[y-2][x-2] + (1) * input[y-2][x-1] + (1) * input[y-2][x+0] + (1) * input[y-2][x+1] + (1) * input[y-2][x+2] + (1) * input[y-1][x-2] + (1) * input[y-1][x-1] + (1) * input[y-1][x+0] + (1) * input[y-1][x+1] + (1) * input[y-1][x+2] + (1) * input[y+0][x-2] + (1) * input[y+0][x-1] + (1) * input[y+0][x+0] + (1) * input[y+0][x+1] + (1) * input[y+0][x+2] + (1) * input[y+1][x-2] + (1) * input[y+1][x-1] + (1) * input[y+1][x+0] + (1) * input[y+1][x+1] + (1) * input[y+1][x+2] + (1) * input[y+2][x-2] + (1) * input[y+2][x-1] + (1) * input[y+2][x+0] + (1) * input[y+2][x+1] + (1) * input[y+2][x+2]) / 25;
  }
}
