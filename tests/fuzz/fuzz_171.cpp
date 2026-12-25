static inline int mn(int a, int b) { return a < b ? a : b; }
static inline int mx(int a, int b) { return a > b ? a : b; }
static inline unsigned umn(unsigned a, unsigned b) { return a < b ? a : b; }
static inline int ab(int a) { return a < 0 ? (int)(0u - (unsigned)a) : a; }
void f(unsigned char input[64][64], unsigned char output[64][64]) {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) {
    if (y < 2 || y >= 62 || x < 2 || x >= 62) { output[y][x] = 0; continue; }
    output[y][x] = (unsigned char)((int)(mn((int)((((int)(mn((int)((unsigned)input[y+1][x-2]), (int)((unsigned short)input[y+0][x+2]))) > (int)((int)((unsigned)((unsigned)input[y+1][x+2]) - (unsigned)((unsigned)input[y+1][x+0])))) ? (int)((int)((unsigned)((unsigned)input[y+1][x+2]) - (unsigned)((unsigned)input[y+1][x+0]))) : (int)(((unsigned)((short)input[y+1][x+0]) % 10u)))), (int)(mn((int)((int)((unsigned)((int)input[y+1][x+2]) << 9)), (int)(mx((int)((int)input[y-2][x-1]), (int)((short)input[y+2][x+0]))))))) ^ (int)(((unsigned)(((unsigned)(((int)((unsigned char)input[y+1][x+2]) >> 7)) / 273u)) >> 3)));
  }
}
