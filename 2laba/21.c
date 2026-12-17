#include <stdio.h>

int main1(){
    int n1 = 12;
    int n2 = 18;
    int i = 0;
    for (i=n1; !(n1 % i ==0 && n2 % i ==0); i--);
printf("НОД %d %d %d\n",n1, n2, i);
}