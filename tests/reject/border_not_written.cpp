void f(unsigned char input[64][64], unsigned char output[64][64]) { for (int y = 1; y < 63; y++) for (int x = 1; x < 63; x++) output[y][x] = (input[y][x-1] + input[y][x+1]) >> 1; }
