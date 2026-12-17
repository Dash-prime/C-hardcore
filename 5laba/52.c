#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main2(){
    int n = 10;
    double re[n];
    double im[n];
    srand(time(NULL));
    for (int k = 0; k < n; k++) {
        re[k] = rand() - rand();
        im[k] = rand() - rand();
        printf("s[%d] = %.1f + j*(%.1f)\n", k, re[k], im[k]);
    }
        double E = 0.0;
    for (int k = 0; k < n; k++) {
        E += re[k] * re[k] + im[k] * im[k];
    }
    printf("\nЭнергия сигнала E = %.2f\n", E);
        double max_re = re[0];
    int max_idx = 0;

    for (int k = 1; k < n; k++) {
        if (re[k] > max_re) {
            max_re = re[k];
            max_idx = k;
        }
    }
    printf("Максимальный элемент реальной части: %.1f (индекс %d)\n", max_re, max_idx);
}