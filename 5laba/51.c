#include <stdio.h>

int main1(){
    int arr[] = {9, 10, 12, 16, 20, 24, 27, 28, 25, 19, 15, 11};
    int sum = 0;
    int min = arr[0];
    int max = arr[0];
    int min_idx = 0;
    int max_idx = 0;

    for (int i = 0; i < 12; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    for (int i = 0; i < 12; i++) {
        sum = sum + arr[i];
    }

    printf("Сумма элементов = %d\n", sum);
    float srednee_am = sum/12.0;
    printf("Среднее арифметическое = %f\n", srednee_am);
    
    for (int i = 1; i < 12; i++) {
        if (arr[i] < min) {
            min = arr[i];
            min_idx = i;
        }
        if (arr[i] > max) {
            max = arr[i];
            max_idx = i;
        }
    }
    printf("Минимальный элемент: %d (индекс %d)\n", min, min_idx);
    printf("Максимальный элемент: %d (индекс %d)\n", max, max_idx);    
}