static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 2 || y >= 62 || x < 2 || x >= 62) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)(mx((int)((int)input[y+2][x+1]), (int)(((int)(((255u) & ((short)input[y+0][x+1]))) / 3)))) ^ (int)((((int)((short)127) > (int)(mx((int)((int)((unsigned)(16) - (unsigned)((signed char)input[y-1][x+0]))), (int)(((int)((unsigned)input[y+2][x+1]) % 3))))) ? (int)(mx((int)((int)((unsigned)(16) - (unsigned)((signed char)input[y-1][x+0]))), (int)(((int)((unsigned)input[y+2][x+1]) % 3)))) : (int)((int)((unsigned)((((unsigned short)input[y-1][x+2]) ^ ((unsigned)input[y-2][x+1]))) + (unsigned)((int)((unsigned)((unsigned short)input[y+0][x+1]) + (unsigned)(2147483647))))))));
  }
}
