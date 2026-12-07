#include "bsq.h"

static int is_print(char c) {
    return c >= 32 && c <= 126;
}

static int parse_header(FILE *fp, int *rows, char *emp, char *obs, char *full) {
    char *line = NULL;
    size_t cap = 0;
    ssize_t len = getline(&line, &cap, fp);
    int ok = 0;

    if (len >= 7 && line[len - 1] == '\n') {
        int i = 0;
        long r = 0;
        while (line[i] >= '0' && line[i] <= '9') {
            r = r * 10 + (line[i++] - '0');
            if (r > 2147483647)
                break;
        }
        if (i > 0 && r > 0 && r <= 2147483647 && i + 7 == len
            && line[i] == ' ' && line[i + 2] == ' ' && line[i + 4] == ' ') {
            *rows = (int)r;
            *emp = line[i + 1];
            *obs = line[i + 3];
            *full = line[i + 5];
            if (is_print(*emp) && is_print(*obs) && is_print(*full)
                && *emp != *obs && *emp != *full && *obs != *full)
                ok = 1;
        }
    }
    free(line);
    return ok;
}

static void free_grid(char **grid, int rows) {
    if (!grid)
        return;
    for (int i = 0; i < rows; i++)
        free(grid[i]);
    free(grid);
}

static void solve(FILE *fp) {
    int rows = 0, cols = -1;
    char emp = 0, obs = 0, full = 0;

    if (!parse_header(fp, &rows, &emp, &obs, &full)) {
        fprintf(stderr, "map error\n");
        return;
    }

    char **grid = calloc((size_t)rows, sizeof(char *));
    if (!grid)
        return;

    for (int r = 0; r < rows; r++) {
        char *line = NULL;
        size_t cap = 0;
        ssize_t len = getline(&line, &cap, fp);
        if (len < 2 || line[len - 1] != '\n' || (r > 0 && len - 1 != cols)) {
            free(line);
            free_grid(grid, rows);
            fprintf(stderr, "map error\n");
            return;
        }
        cols = (int)(len - 1);
        for (int c = 0; c < cols; c++) {
            if (line[c] != emp && line[c] != obs) {
                free(line);
                free_grid(grid, rows);
                fprintf(stderr, "map error\n");
                return;
            }
        }
        grid[r] = line;
    }

    char *extra = NULL;
    size_t ecap = 0;
    if (getline(&extra, &ecap, fp) != -1) {
        free(extra);
        free_grid(grid, rows);
        fprintf(stderr, "map error\n");
        return;
    }
    free(extra);

    int *dp = calloc((size_t)rows * (size_t)cols, sizeof(int));
    if (!dp) {
        free_grid(grid, rows);
        return;
    }

    int best = 0, best_r = 0, best_c = 0;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == obs) {
                dp[r * cols + c] = 0;
            } else if (r == 0 || c == 0) {
                dp[r * cols + c] = 1;
            } else {
                int a = dp[(r - 1) * cols + c];
                int b = dp[r * cols + (c - 1)];
                int d = dp[(r - 1) * cols + (c - 1)];
                int m = a < b ? a : b;
                if (d < m)
                    m = d;
                dp[r * cols + c] = m + 1;
            }
            if (dp[r * cols + c] > best) {
                best = dp[r * cols + c];
                best_r = r;
                best_c = c;
            }
        }
    }

    for (int r = best_r - best + 1; r <= best_r; r++)
        for (int c = best_c - best + 1; c <= best_c; c++)
            grid[r][c] = full;

    for (int r = 0; r < rows; r++)
        fputs(grid[r], stdout);

    free(dp);
    free_grid(grid, rows);
}

int main(int argc, char **argv) {
    if (argc == 1) {
        solve(stdin);
        return 0;
    }
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (!fp)
            fprintf(stderr, "map error\n");
        else {
            solve(fp);
            fclose(fp);
        }
        if (i + 1 < argc)
            fputs("\n", stdout);
    }
    return 0;
}