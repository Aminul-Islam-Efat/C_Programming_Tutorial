#include <stdio.h>
int main (){
    int n;
    printf("Enter total number = ");
    scanf("%d",&n);
    int arr[n];
    int max;
    int i ;
    int even=0,odd=0;
    for(i=0;i<n;i++){
        printf("Enter number %d = ",i+1);
        scanf("%d",&arr[i]);
        if(arr[i]%2==0)
            even++;
        else
            odd++;
    }
    printf("Total even number  %d\n",even);
    printf("Total odd number = %d\n",odd);
    return 0;
}
