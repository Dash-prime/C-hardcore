#include <stdio.h>

int main5(){ 
    int s;
    int a = 17;
    int n;
    for (s=0,n=2; n<a; n++)
        if (a%n==0) s++;
    if (s==0) puts("1 - число простое");
    else puts("0 - число составное");
}