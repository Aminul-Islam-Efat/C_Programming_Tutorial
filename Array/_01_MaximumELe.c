#include <stdio.h>

int main()
{
    int n, i;

    printf("Enter total number = ");
    scanf("%d", &n);

    int arr[n];

    for (i = 0; i < n; i++)
    {
        printf("Enter number %d = ", i + 1);
        scanf("%d", &arr[i]);
    }

    int max = arr[0];

    for (i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    printf("The Maximum number = %d\n", max);

    return 0;
}
