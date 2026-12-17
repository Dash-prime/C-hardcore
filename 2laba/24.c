#include <stdio.h>

int main4(){
    int n = 0;
    int a = 10;
    for (n=2; n<a && a%n!=0; n++);
    if (n==a) puts("1 - число простое");
    else puts("0 - число составное");
}