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

    for(i = 0; i < wiersze; i++) {
        for(j = 0; j < kolumny; j++) {
            printf("%4d ", m[i][j]);
        }
        printf("\n");
    }
}

int mnoz_macierze(int A[6][6], int wA, int kA, int B[6][6], int wB, int kB, int C[6][6]) {
    int i, j, k;

    if(kA != wB) {
        return -1;
    }

    for(i = 0; i < wA; i++) {
        for(j = 0; j < kB; j++) {
            C[i][j] = 0;
            for(k = 0; k < kA; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return 0;
}

int main() {
    int A[6][6], B[6][6], C[6][6];
    int wA, kA, wB, kB;
    int wynik_mnozenia;
    int opcja;

    while(1) {
        printf("\n=== KALKULATOR MACIERZY (MNOZENIE) ===\n");
        printf("1. Pomnoz dwie macierze\n");
        printf("2. Wyjscie\n");
        printf("Wybierz opcje: ");
        scanf("%d", &opcja);

        if(opcja == 2) {
            break;
        }

        if(opcja == 1) {
            printf("\n--- MACIERZ A ---\n");
            wczytaj_macierz(A, &wA, &kA);

            printf("\n--- MACIERZ B ---\n");
            wczytaj_macierz(B, &wB, &kB);

            printf("\nMacierz A (%dx%d):\n", wA, kA);
            wyswietl_macierz(A, wA, kA);

            printf("\nMacierz B (%dx%d):\n", wB, kB);
            wyswietl_macierz(B, wB, kB);

            wynik_mnozenia = mnoz_macierze(A, wA, kA, B, wB, kB, C);

            if(wynik_mnozenia == -1) {
                printf("\nBLAD: Mnozenie niemozliwe! Liczba kolumn macierzy A (%d) musi byc rowna liczbie wierszy macierzy B (%d).\n", kA, wB);
            } else {
                printf("\nWynik mnozenia A * B (%dx%d):\n", wA, kB);
                wyswietl_macierz(C, wA, kB);
            }
        } else {
            printf("Nieznana opcja. Sprobuj ponownie.\n");
        }
    }

    return 0;
}
