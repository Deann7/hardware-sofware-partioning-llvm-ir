static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 1 || y >= 63 || x < 1 || x >= 63) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)(((((int)(ab((int)((int)input[y+1][x+0]))) >> 4)) ^ ((((int)((((unsigned char)input[y-1][x+0]) & (3u))) > (int)((int)((unsigned)((unsigned short)input[y-1][x+1]) << 9))) ? (int)((int)((unsigned)((unsigned short)input[y-1][x+1]) << 9)) : (int)((int)((unsigned)(7) * (unsigned)(1000))))))) ^ (int)(((unsigned)(mx((int)((short)input[y+0][x+1]), (int)(((int)((unsigned short)input[y+0][x-1]) >> 9)))) >= (unsigned)((int)((unsigned)((((unsigned)input[y-1][x-1]) ^ (128))) * (unsigned)((int)((unsigned)((int)input[y+0][x-1]) - (unsigned)((int)input[y-1][x+0]))))))));
  }
}
