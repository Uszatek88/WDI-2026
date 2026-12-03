#include <stdio.h>

void wczytaj_macierz(int m[6][6], int *wiersze, int *kolumny) {
    int i, j;

    do {
        printf("Podaj liczbe wierszy (1-6): ");
        scanf("%d", wiersze);
    } while(*wiersze < 1 || *wiersze > 6);

    do {
        printf("Podaj liczbe kolumn (1-6): ");
        scanf("%d", kolumny);
    } while(*kolumny < 1 || *kolumny > 6);

    printf("Wprowadz elementy macierzy:\n");
    for(i = 0; i < *wiersze; i++) {
        for(j = 0; j < *kolumny; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &m[i][j]);
        }
    }
}

void wyswietl_macierz(int m[6][6], int wiersze, int kolumny) {
    int i, j;

    printf("\nMacierz (%dx%d):\n", wiersze, kolumny);
    for(i = 0; i < wiersze; i++) {
        for(j = 0; j < kolumny; j++) {
            printf("%4d ", m[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int macierz[6][6];
    int w, k;

    wczytaj_macierz(macierz, &w, &k);
    wyswietl_macierz(macierz, w, k);

    return 0;
}
