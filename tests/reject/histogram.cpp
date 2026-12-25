void f(unsigned char input[64][64], int h[256]) { for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) h[input[y][x]]++; }
