#include <stdio.h>

int main3(){
    int n = 24;
    int i = 0;
    int rssi[24] = {-42, -55, -67, -81, -88, -79, -60, -45, -39, -52,
-63, -74, -85, -90, -77, -58, -44, -41, -53, -66, -72, -80, -59,
-47};
    int del_idx = 0;
    while (i<n){
        if (rssi[i]<0){
            for(int j = i; j < n-1; j++){
                rssi[j] = rssi[j+1];
            }
            n --;
        } else {
            i ++;
        }
    }
    for (int k = 0; k < n; k++){
        printf("%d", rssi[k]);
    }
}