#include <stdio.h>
int main()
{
    int n;
    printf("Enter n = ");
    scanf("%d", &n);
    int arr[n + 1];
    for (int i = 0; i < n; i++)
    {
        printf("Enter number %d = ", 1 + i);
        scanf("%d", &arr[i]);
    }
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    int value;
    int exitval;
    printf("Enter which elemetn you want to cng = ");
    scanf("%d", &exitval);
    printf("Enter value = ");
    scanf("%d", &value);
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == exitval)
        {
            arr[i] = value;
        }
    }
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}
