#include <stdio.h>

int main3(){
    int n;
    int a = 7;
    for (n=2; n<a; n++)
        if (a%n==0) break;
    if (n==a) puts("1 - число составное");
    else puts("0 - число простое");
}