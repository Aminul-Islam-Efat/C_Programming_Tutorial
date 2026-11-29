#include <stdio.h>
int main (){
    int n;
    printf("Enter total number = ");
    scanf("%d",&n);
    int arr[n];
    int max;
    int i ;
    for(i=0;i<n;i++){
        printf("Enter number %d = ",i+1);
        scanf("%d",&arr[i]);
        max = arr[0];
        if(arr[i]>=max) 
            max = arr[i];

    }
    printf("The Maximum  number = %d\n",max);
    return 0;
}
