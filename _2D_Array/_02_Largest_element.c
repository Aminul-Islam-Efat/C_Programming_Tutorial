#include <stdio.h>

int main() {
    int m ,n;
    printf("Enter row and colum = ");
    scanf("%d %d",&m,&n);
    int arr[m][n];
  
    printf("First array");
    for(int i = 0;i<m;i++){
        for(int j = 0;j<n;j++){
            scanf("%d",&arr[i][j]);
        }
        printf("\n");
    }
    int first;
    int last;
   int  max = arr[0][0];
    for(int i = 0;i<m;i++){
        for(int j= 0;j<n;j++){
            if(max<arr[i][j]);
            first = i;
            last = j;
        }
    }
printf("Largest number position in matrix [%d][%d]",first,last);
    return 0;
}
