static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)((unsigned short)(((int)((int)umn((unsigned)((short)128), (unsigned)((unsigned)input[y-1][x+1]))) / 9))) ^ (int)((int)((unsigned)(((unsigned)(((unsigned)(2147483647) / 5u)) / 5u)) * (unsigned)(((unsigned)(((int)((unsigned short)input[y+1][x+0]) % 3)) >> 10)))));
  }
}
