#include <stdio.h>
int main()
{
    int n;
    printf("Enter total number = ");
    scanf("%d", &n);
    int arr[n];
    int i,j,count=0;
    

    for (i = 0; i < n; i++)
    {
        printf("Enter number %d = ", i + 1);
        scanf("%d", &arr[i]);
    }
    int search ;
    printf("Enter search number = ");
    scanf("%d",&search);
    for(j = 0;j<n;j++){
        if(search == arr[j]){
        count++;
        }
    }
    printf("%d time.\n\n",count);
    return 0;
}
