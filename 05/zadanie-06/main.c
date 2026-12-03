#include <stdio.h>

int main() {
    int i, j, k;
    int tablica[4][4];
    int temp;

    for(i = 0; i < 4; i++) {
        for(j = 0; j < 4; j++) {
            printf("Podaj tablica[%d][%d]: ", i, j);
            scanf("%d", &tablica[i][j]);
        }
    }

    for(i = 0; i < 4; i++) {
        for(j = 0; j < 4 - 1; j++) {
            for(k = 0; k < 4 - j - 1; k++) {
                if(tablica[i][k] > tablica[i][k + 1]) {
                    temp = tablica[i][k];
                    tablica[i][k] = tablica[i][k + 1];
                    tablica[i][k + 1] = temp;
                }
            }
        }
    }

    printf("\nTablica po posortowaniu wierszy:\n");
    for(i = 0; i < 4; i++) {
        for(j = 0; j < 4; j++) {
            printf("%4d ", tablica[i][j]);
        }
        printf("\n");
    }

    return 0;
}
