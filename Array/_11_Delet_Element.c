
#include <stdio.h>
int main()
{
    int n;
    printf("Enter n = ");
    scanf("%d", &n);
    int arr[n];
    for (int i = 0; i < n; i++)
    {
        printf("Enter number %d = ", 1 + i);
        scanf("%d", &arr[i]);
    }
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
  

    int delind;
    printf("\nEnter delet element index  = ");
    scanf("%d", &delind);

// delet value
    for (int i = delind; i < n - 1; i++)
    {
        arr[i] = arr[i + 1];
    }
    for (int i = 0; i < n - 1; i++)
    {
        printf("%d ", arr[i]);
    }
    return 0;
}
