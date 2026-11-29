#include <stdio.h>
int main()
{
    int n;
    printf("Entter array size = ");
    scanf("%d",&n);

   int arr1[n] ;
   int arr2[n];
   for(int i = 0;i<n;i++){
            printf("Enter number  %d = ",i+1);
           scanf("%d",&arr1[i]);
   }


   for(int i = 0;i<n;i++){
    arr2[i] = arr1[i];
   }
   printf("Print copy array \n");
   for(int i = 0; i<n;i++){
    printf("%d\n",arr2[i]);
   }

    return 0;
}
