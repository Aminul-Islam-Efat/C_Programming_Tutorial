#include <stdio.h>
int main (){
    int n;
    printf("Enter n = ");
    scanf("%d",&n);

    int arr[n];
    for(int i = 0; i<n;i++){
        printf("Enter number %d = ",i+1);
        scanf("%d",&arr[i]);
    }
    int fac[__INT8_MAX__]={0};
    for(int i = 0;i<n;i++){
        fac[arr[i]]++;
    }
    printf("Duplicate num = ");
    for(int i = 0;i<__INT8_MAX__;i++){
        if(fac[i]>1)
        printf("%d  ",i);
    }

}
