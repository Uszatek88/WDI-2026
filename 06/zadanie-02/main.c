#include <stdio.h>

int main(){

    int i, j;
    int tab[3][3];

    for(i=0;i<3;i++){
        for (j=0;j<3;j++){
             printf("Podaj tablica[%d][%d]: ", i, j);
            scanf("%d", &tab[i][j]);
        }
        printf("\n");
    }

    printf("\nTranspozycja tablicy 3x3:\n");
    for(j=0;j<3;j++){
        for (i=0;i<3;i++){
            printf("%4d", tab[i][j]);
        }
        printf("\n");
    }

    return 0;
}
