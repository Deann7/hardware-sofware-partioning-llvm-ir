static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)((int)((unsigned)(mx((int)((unsigned short)(0u)), (int)(mx((int)((unsigned)input[y-1][x+1]), (int)((short)input[y-1][x+1]))))) + (unsigned)(((((int)((signed char)input[y+0][x+0]) / 3)) | ((((signed char)input[y-1][x+0]) & ((unsigned short)input[y-1][x-1]))))))) ^ (int)((int)((unsigned)(mn((int)(mn((int)((unsigned short)input[y+0][x-1]), (int)((unsigned short)input[y+0][x-1]))), (int)((int)((unsigned)((signed char)input[y+0][x+0]) << 5)))) + (unsigned)(((int)((((unsigned)input[y-1][x+1]) & ((signed char)input[y+1][x+0]))) / 273)))));
  }
}
