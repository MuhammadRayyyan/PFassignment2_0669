#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int n, g;
    fscanf(fp, "%d", &n);
    fscanf(fp, "%d", &g);

    int **curr_grid = (int **)malloc(n * sizeof(int *));
    int **next_grid = (int **)malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++) {
        curr_grid[i] = (int *)malloc(n * sizeof(int));
        next_grid[i] = (int *)malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(fp, "%d", &curr_grid[i][j]);
        }
    }
    fclose(fp);

    for (int gen = 0; gen < g; gen++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int neighbors = 0;
                for (int r = -1; r <= 1; r++) {
                    for (int c = -1; c <= 1; c++) {
                        if (r == 0 && c == 0) continue;
                        int nr = i + r;
                        int nc = j + c;
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                            neighbors += curr_grid[nr][nc];
                        }
                    }
                }

                if (curr_grid[i][j] == 1) {
                    if (neighbors < 2 || neighbors > 3) {
                        next_grid[i][j] = 0;
                    } else {
                        next_grid[i][j] = 1;
                    }
                } else {
                    if (neighbors == 3) {
                        next_grid[i][j] = 1;
                    } else {
                        next_grid[i][j] = 0;
                    }
                }
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                curr_grid[i][j] = next_grid[i][j];
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", curr_grid[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++) {
        free(curr_grid[i]);
        free(next_grid[i]);
    }
    free(curr_grid);
    free(next_grid);

    return 0;
}
