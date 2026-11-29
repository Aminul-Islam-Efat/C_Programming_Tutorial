#include <stdio.h>
int main()
{
    int n;
    printf("Enter total number = ");
    scanf("%d", &n);
    int arr[n];
    int i, j, count = 0, k, last;

    for (i = 0; i < n; i++)
    {
        printf("Enter number %d = ", i + 1);
        scanf("%d", &arr[i]);
    }
    int search;
    printf("Enter search number = ");
    scanf("%d", &search);
    for (j = 0; j < n; j++)
    {
        if (search == arr[j])
        {
            count++;
            if (count == 1)
                break;
        }
    }
    for (k = 0; k < n; k++)
    {
        if (search == arr[k])
            last = k;
    }
    printf("Position 1st time  = %d\n\n", j + 1);
    printf("Position Last time = %d\n\n", k);

    return 0;
}
