#include <stdio.h>
int main()
{
    int n;
    
    printf("Enter number = ");
    scanf("%d",&n);

   int arr[n];
   for(int i = 0;i<n;i++){
    scanf("%d",&arr[i]);
   }
   int frq[__INT8_MAX__]={0};
   for(int i = 0;i<n;i++){
        frq[arr[i]]++;
   }

   for(int i = 0;i<__INT8_MAX__;i++){
        if(frq[i]>0)
            printf("%d = %d\n",i,frq[i]);

   }

return 0;


   



}
