#include <stdio.h>

int main2(){
    int n = 10;
    int a = 2;
    int b = 5;
    for (n=a; n%a!=0 || n%b!=0; n++);
printf("НОК %d %d %d\n", a, b, n);
}