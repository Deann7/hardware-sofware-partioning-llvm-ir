static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)((signed char)(ab((int)((int)((unsigned)(2) * (unsigned)((short)16)))))) ^ (int)((int)((unsigned)((int)((unsigned)(((unsigned)((short)255) >> 12)) - (unsigned)(((int)((signed char)input[y+0][x-1]) / 10)))) + (unsigned)((signed char)((signed char)(1))))));
  }
}
