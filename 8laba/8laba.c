#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum { EMPTY = 0, TREE = 1, FIRE = 2, WATER = 3 };

// 1. Выделение памяти под матрицу rows x cols
int **alloc_grid(int rows, int cols) {
    int **g = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        g[i] = malloc(cols * sizeof(int));
    }
    return g;
}

// 2. Освобождение памяти
void free_grid(int **g, int rows) {
    for (int i = 0; i < rows; i++) free(g[i]);
    free(g);
}

// 3. Заполнение леса: деревья, немного воды и очаг пожара сверху слева
void fill_grid(int **g, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int r = rand() % 100;
            if (r < 10)      g[i][j] = WATER;
            else if (r < 85) g[i][j] = TREE;
            else             g[i][j] = EMPTY;
        }
    }
    g[0][0] = FIRE; // начальный очаг (ветер понесет его вправо и вниз)
}

// 4. Печать кадра
void print_grid(int **g, int rows, int cols) {
    const char sym[] = { '.', 'T', 't', '~' };
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) putchar(sym[g[i][j]]);
        putchar('\n');
    }
}

// 5. Обработка одного тика (ветер дует вправо и вниз)
void step_fire(int **cur, int **next, int rows, int cols, int prob,
               int *burning, int *burned_total) {
    *burning = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (cur[i][j] == FIRE) {
                next[i][j] = EMPTY; // огонь прогорает за 1 тик
                (*burned_total)++;
            } else if (cur[i][j] == TREE) {
                // Ветер вправо и вниз: дерево загорается от верхнего или левого соседа
                int fire_near = (i > 0 && cur[i - 1][j] == FIRE) ||
                                (j > 0 && cur[i][j - 1] == FIRE);
                if (fire_near && (rand() % 100 < prob)) {
                    next[i][j] = FIRE;
                    (*burning)++;
                } else {
                    next[i][j] = TREE;
                }
            } else {
                next[i][j] = cur[i][j]; // пустота и вода не меняются
            }
        }
    }
}

int main(int argc, char **argv) {
    // Параметры из argv (или значения по умолчанию)
    int rows  = (argc > 1) ? atoi(argv[1]) : 10;
    int cols  = (argc > 2) ? atoi(argv[2]) : 20;
    int ticks = (argc > 3) ? atoi(argv[3]) : 8;
    int prob  = (argc > 4) ? atoi(argv[4]) : 80; // вероятность поджога, %

    srand((unsigned)time(NULL));
    int **cur  = alloc_grid(rows, cols);
    int **next = alloc_grid(rows, cols);
    fill_grid(cur, rows, cols);

    int burned_total = 0;
    clock_t start = clock();

    for (int t = 1; t <= ticks; t++) {
        int burning = 0;
        step_fire(cur, next, rows, cols, prob, &burning, &burned_total);

        // Меняем указатели местами вместо копирования всей матрицы
        int **tmp = cur; cur = next; next = tmp;

        printf("Тик %d | Горит: %d | Сгорело всего: %d\n", t, burning, burned_total);
        print_grid(cur, rows, cols);
        putchar('\n');
    }

    double elapsed = (double)(clock() - start) / CLOCKS_PER_SEC;
    printf("Время работы: %.6f сек\n", elapsed);

    free_grid(cur, rows);
    free_grid(next, rows);
    return 0;
}