static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 2 || y >= 62 || x < 2 || x >= 62) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)((((int)((int)((unsigned)((((short)input[y+0][x-2]) ^ ((short)input[y-1][x-1]))) + (unsigned)((((unsigned short)input[y-2][x-1]) ^ ((unsigned)input[y-2][x-1]))))) > (int)((((int)((unsigned)((unsigned)input[y-1][x+2]) + (unsigned)((int)input[y-2][x-1]))) & (((int)((unsigned short)input[y+1][x-2]) >> 1))))) ? (int)((((int)((unsigned)((unsigned)input[y-1][x+2]) + (unsigned)((int)input[y-2][x-1]))) & (((int)((unsigned short)input[y+1][x-2]) >> 1)))) : (int)((int)((unsigned)((signed char)input[y+0][x+2]) << 10)))) ^ (int)((int)((unsigned)(((int)((int)((unsigned)((unsigned short)input[y-1][x+0]) << 3)) / 273)) + (unsigned)(((unsigned)((int)((unsigned)(2u) - (unsigned)((unsigned)input[y-1][x+2]))) >> 9)))));
  }
}
