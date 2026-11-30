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

    printf("Initial array: ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    int value, index;
    printf("\nEnter index = ");
    scanf("%d", &index);
    printf("Enter insert element value = ");
    scanf("%d", &value);

    if (index < 0 || index > n)
    {
        printf("Invalid index!\n");
        return 1;
    }

    for (int i = n; i > index; i--)
    {
        arr[i] = arr[i - 1];
    }

    arr[index] = value;

    printf("Updated array: ");
    for (int i = 0; i <= n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
