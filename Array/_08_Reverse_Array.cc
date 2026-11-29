#include <stdio.h>
int main()
{
    int n;
    printf("Enter total number = ");
    scanf("%d", &n);
    int arr[n];
    int i, j;

    for (i = 0; i < n; i++)
    {
        printf("Enter number %d = ", i + 1);
        scanf("%d", &arr[i]);
    }
    //print reverse array
    for(j = n-1;j>=0;j--){
        printf("%d\n",arr[j]);
    }
    

    return 0;
}
