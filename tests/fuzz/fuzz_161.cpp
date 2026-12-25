static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 2 || y >= 62 || x < 2 || x >= 62) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)((int)((unsigned)(2u) * (unsigned)((((int)((unsigned char)input[y+2][x+0]) > (int)((((signed char)input[y+2][x-1]) | ((short)input[y-2][x+2])))) ? (int)((((signed char)input[y+2][x-1]) | ((short)input[y-2][x+2]))) : (int)(((int)((unsigned)input[y+0][x-2]) % 273)))))) ^ (int)((unsigned short)((int)((unsigned)(ab((int)((unsigned char)input[y-2][x+2]))) << 1))));
  }
}
