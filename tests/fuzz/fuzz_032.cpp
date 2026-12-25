static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)((((int)(((int)(((unsigned)((signed char)input[y+1][x-1]) % 10u)) % 3)) > (int)(((int)((int)((unsigned)(41) << 8)) >> 7))) ? (int)(((int)((int)((unsigned)(41) << 8)) >> 7)) : (int)((((short)input[y+0][x-1]) | (((int)((unsigned)input[y+1][x-1]) >> 8)))))) ^ (int)((int)((unsigned)(((unsigned)(((3u) | (2147483647))) % 5u)) * (unsigned)((((int)((unsigned)((short)7) + (unsigned)((signed char)input[y+0][x+0]))) & (((int)(1u) >> 9)))))));
  }
}
