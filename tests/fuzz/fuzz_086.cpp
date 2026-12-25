static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 2 || y >= 62 || x < 2 || x >= 62) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)((((int)((unsigned)((((int)(255u) > (int)((unsigned)input[y+0][x+1])) ? (int)((unsigned)input[y+0][x+1]) : (int)((int)input[y+1][x-1]))) + (unsigned)(((unsigned)((unsigned)input[y+1][x-1]) / 9u)))) | ((int)((unsigned)(((0u) ^ ((signed char)input[y+1][x+1]))) + (unsigned)((short)input[y-2][x-1]))))) ^ (int)(mn((int)(mx((int)((int)((unsigned)((unsigned char)input[y+2][x-2]) + (unsigned)((unsigned short)input[y+1][x+2]))), (int)(mn((int)(3u), (int)((signed char)input[y-1][x+1]))))), (int)((int)((unsigned)((((unsigned char)input[y+1][x-2]) ^ (2147483647u))) + (unsigned)((((unsigned short)input[y+2][x-1]) ^ ((unsigned char)input[y+0][x-1]))))))));
  }
}
