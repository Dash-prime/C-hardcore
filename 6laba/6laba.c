#include <stdio.h>

// Построение минора
void getMinor(int n, double src[n][n], double dest[n - 1][n - 1], int skipStolb) {
    int stroka_dest = 0;
    for (int i_count = 1; i_count < n; i_count++) {
        int stolb_dest = 0;
        for (int j_count = 0; j_count < n; j_count++) {
            if (j_count != skipStolb) {
                dest[stroka_dest][stolb_dest] = src[i_count][j_count];
                stolb_dest++;
            }
        }
        stroka_dest++;
    }
}

// Подсчёт определителя
double determinant(int n, double mat[n][n]) {
    if (n == 1) {
        return mat[0][0];
    }
    if (n == 2) {
        return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];
    }

    double det = 0;
    double minor[n - 1][n - 1];
    int sign = 1; 

    for (int stolb_count = 0; stolb_count < n; stolb_count++) {
        getMinor(n, mat, minor, stolb_count);
        det = det + sign * mat[0][stolb_count] * determinant(n - 1, minor);
        sign = -sign; // меняем знак 
    }

    return det;
}

// Решение крамером
void solveCramer(int testNum, int n, double A[n][n], double B[n]) {
    printf("--- Система %d ---\n", testNum);

    double mainDet = determinant(n, A); // главный определитель

    if (mainDet == 0) {
        printf("Решения нет, определитель равен 0.\n\n");
        return;
    }

    double temp[n][n]; // временная копия матрицы A
    double X[n];       // массив для ответов

    for (int col = 0; col < n; col++) {
        // Копируем матрицу и заменяем столбцы
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j == col) {
                    temp[i][j] = B[i];
                } else {
                    temp[i][j] = A[i][j];
                }
            }
        }

        double detCol = determinant(n, temp); // вспомогательный определитель
        X[col] = detCol / mainDet;            // находим корень
    }

    // Вывод найденных корней на экран
    for (int i = 0; i < n; i++) {
        if (X[i] > -0.0001 && X[i] < 0.0001) {
            X[i] = 0; // убираем минус у нуля (-0.00 -> 0.00)
        }
        printf("x%d = %.2f\n", i + 1, X[i]);
    }
    printf("\n");
}

int main(void) {
    // Система 7
    double A7[4][4] = {
        {2,  5, 4, 1},
        {1,  3, 2, 1},
        {2, 10, 9, 7},
        {3,  8, 9, 2}
    };
    double B7[4] = {20, 11, 40, 37};
    solveCramer(7, 4, A7, B7);

    // Система 8
    double A8[4][4] = {
        {1, 3, 5, 7},
        {3, 5, 7, 1},
        {5, 7, 1, 3},
        {7, 1, 3, 5}
    };
    double B8[4] = {12, 0, 4, 16};
    solveCramer(8, 4, A8, B8);

    // Система 9
    double A9[8][8] = {
        { 2, 6, -2,  3,  3, 6,  1,  6},
        { 1, 4,  4,  2,  4, 7, -2,  3},
        { 3, 6,  7, -1,  0, 5,  3,  1},
        { 7, 3,  6,  0,  7, 4,  2,  4},
        { 1, 0, -1,  2,  3, 6,  0, -2},
        {-1, 0,  2,  6, -2, 0,  5, -1},
        { 4, 5, -2,  7,  4, 4,  5, -2},
        { 3, 3,  4,  6, -2, 6, -2,  2}
    };
    double B9[8] = {22, 39, 34, 23, 3, 26, 17, 37};
    solveCramer(9, 8, A9, B9);

    return 0;
}
