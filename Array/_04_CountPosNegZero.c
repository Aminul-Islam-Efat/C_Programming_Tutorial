#include <stdio.h>
int main()
{
    int n;
    printf("Enter total number = ");
    scanf("%d", &n);
    int arr[n];
    int i;
    int pos = 0, neg = 0, zero = 0;
    for (i = 0; i < n; i++)
    {
        printf("Enter number %d = ", i + 1);
        scanf("%d", &arr[i]);
        if (arr[i] > 0)
            pos++;
        if (arr[i] < 0)
            neg++;
        if(arr[i]==0)
            zero++;
    }
    printf("Total positive number  %d\n", pos);
    printf("Total negative number = %d\n", neg);
    printf("Total Zero = %d\n",zero);
    return 0;
}
