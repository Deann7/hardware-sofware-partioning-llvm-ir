static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)(((unsigned)((int)((unsigned)((int)((unsigned)((short)input[y+1][x-1]) * (unsigned)((unsigned short)input[y+1][x+0]))) - (unsigned)(mx((int)((unsigned short)input[y+1][x-1]), (int)(1000u))))) / 9u)) ^ (int)(((((unsigned)(((unsigned)((signed char)input[y+1][x+0]) / 10u)) / 10u)) | (mx((int)((int)((unsigned)((signed char)input[y+0][x-1]) * (unsigned)((int)input[y+0][x+0]))), (int)((int)((unsigned)(16) << 1)))))));
  }
}
