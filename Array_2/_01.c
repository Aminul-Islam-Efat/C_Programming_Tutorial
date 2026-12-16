#include <stdio.h>

int main()
{
    int n;
    int max;
    printf("Enter number of elements (N): ");
    scanf("%d",&n);
    int arr[n];

    printf("Enter %d integers:\n", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
        max = arr[0];
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    printf("Largest element = %d\n", max);

    return 0;
}
