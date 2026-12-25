static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 2 || y >= 62 || x < 2 || x >= 62) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)((((int)(128u) > (int)(mx((int)((int)((unsigned)(41u) * (unsigned)((unsigned char)input[y+2][x+2]))), (int)(((unsigned)(41u) >= (unsigned)((unsigned char)input[y-1][x+1])))))) ? (int)(mx((int)((int)((unsigned)(41u) * (unsigned)((unsigned char)input[y+2][x+2]))), (int)(((unsigned)(41u) >= (unsigned)((unsigned char)input[y-1][x+1]))))) : (int)(mx((int)(((unsigned)((unsigned short)input[y-1][x+1]) % 5u)), (int)(((1000) & (16u))))))) ^ (int)(3));
  }
}
