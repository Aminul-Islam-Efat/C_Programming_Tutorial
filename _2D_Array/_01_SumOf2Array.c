#include <stdio.h>

int main() {
    int m ,n;
    printf("Enter row and colum = ");
    scanf("%d %d",&m,&n);
    int arr[m][n];
    int arr2[m][n];
    int res[m][n];
    printf("First array");
    for(int i = 0;i<m;i++){
        for(int j = 0;j<n;j++){
            scanf("%d",&arr[i][j]);
        }
        printf("\n");
    }
    printf("Second array");
     for(int i = 0;i<m;i++){
        for(int j = 0;j<n;j++){
            scanf("%d",&arr2[i][j]);
        }
         printf("\n");
    }
    
     for(int i = 0;i<m;i++){
        for(int j = 0;j<n;j++){
            res[i][j]= arr[i][j]+arr2[i][j];
        }
         
    }
    printf("Result \n");
     for(int i = 0;i<m;i++){
        for(int j = 0;j<n;j++){
           printf(" %d ",res[i][j]);
        }
         printf("\n");
    }

    return 0;
}
