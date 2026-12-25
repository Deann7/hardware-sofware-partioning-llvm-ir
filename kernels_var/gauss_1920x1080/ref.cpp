// 3x3 Gaussian blur (binomial 1-2-1 mask, divide by 16).
void gauss_filter(unsigned char input[1080][1920], unsigned char output[1080][1920]) {
    int mask[3][3] = {{1, 2, 1}, {2, 4, 2}, {1, 2, 1}};

    Y_LOOP:
    for (int y = 0; y < 1080; y++) {
        X_LOOP:
        for (int x = 0; x < 1920; x++) {
            if (y == 0 || y == 1079 || x == 0 || x == 1919) {
                output[y][x] = 0;
            } else {
                int acc = 0;
                for (int j = -1; j <= 1; j++) {
                    for (int i = -1; i <= 1; i++) {
                        acc += input[y + j][x + i] * mask[j + 1][i + 1];
                    }
                }
                output[y][x] = (unsigned char)(acc >> 4);
            }
        }
    }
}
