#include "life.h"

static int count_neighbors(unsigned char *g, int w, int h, int x, int y) {
    int n = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0)
                continue;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < w && ny >= 0 && ny < h)
                n += g[ny * w + nx];
        }
    }
    return n;
}

int main(int argc, char **argv) {
    if (argc != 4)
        return 1;

    int w = atoi(argv[1]);
    int h = atoi(argv[2]);
    int iter = atoi(argv[3]);
    if (w <= 0 || h <= 0 || iter < 0)
        return 1;

    unsigned char *cur = calloc((size_t)w * (size_t)h, 1);
    unsigned char *next = calloc((size_t)w * (size_t)h, 1);
    if (!cur || !next) {
        free(cur);
        free(next);
        return 1;
    }

    int x = 0, y = 0, pen = 0;
    char c;
    while (read(0, &c, 1) > 0) {
        if (c == 'w' && y > 0) y--;
        else if (c == 's' && y + 1 < h) y++;
        else if (c == 'a' && x > 0) x--;
        else if (c == 'd' && x + 1 < w) x++;
        else if (c == 'x') pen = !pen;
        if (pen)
            cur[y * w + x] = 1;
    }

    for (int i = 0; i < iter; i++) {
        for (int r = 0; r < h; r++) {
            for (int col = 0; col < w; col++) {
                int n = count_neighbors(cur, w, h, col, r);
                next[r * w + col] = (n == 3 || (n == 2 && cur[r * w + col]));
            }
        }
        unsigned char *tmp = cur;
        cur = next;
        next = tmp;
    }

    for (int r = 0; r < h; r++) {
        for (int col = 0; col < w; col++)
            putchar(cur[r * w + col] ? 'O' : ' ');
        putchar('\n');
    }

    free(cur);
    free(next);
    return 0;
}