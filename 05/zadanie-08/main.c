#include <stdio.h>

int main() {
    int b, s, k, w, r;
    int tablica[3][3][3][3][3];
    int opcja;
    int zb, zs, kc, wr, wi;
    int nowa_wartosc;

    for(b = 0; b < 3; b++) {
        for(s = 0; s < 3; s++) {
            for(k = 0; k < 3; k++) {
                for(w = 0; w < 3; w++) {
                    for(r = 0; r < 3; r++) {
                        tablica[b][s][k][w][r] = 0;
                    }
                }
            }
        }
    }

    while(1) {
        printf("\n--- MENU TABLICY 5D ---\n");
        printf("1. Wyswietl warstwe\n");
        printf("2. Edytuj wartosc\n");
        printf("3. Wyjscie\n");
        printf("Wybierz opcje: ");
        scanf("%d", &opcja);

        if(opcja == 3) {
            break;
        }

        if(opcja == 1) {
            printf("Podaj wspolrzedne (zbior zestaw kostka warstwa): ");
            scanf("%d %d %d %d", &zb, &zs, &kc, &wr);
            
            if(zb >= 0 && zb < 3 && zs >= 0 && zs < 3 && kc >= 0 && kc < 3 && wr >= 0 && wr < 3) {
                printf("\nZawartosc dla ZBIOR=%d, ZESTAW=%d, KOSTKA=%d, WARSTWA=%d:\n", zb, zs, kc, wr);
                for(wi = 0; wi < 3; wi++) {
                    printf("|");
                    for(r = 0; r < 3; r++) {
                        printf("%d|", tablica[zb][zs][kc][wr][wi]);
                    }
                    printf("\n");
                }
            } else {
                printf("Bledne wspolrzedne! Zakres to 0-2.\n");
            }
        } else if(opcja == 2) {
            printf("Podaj wspolrzedne (zbior zestaw kostka warstwa wiersz): ");
            scanf("%d %d %d %d %d", &zb, &zs, &kc, &wr, &wi);
            
            if(zb >= 0 && zb < 3 && zs >= 0 && zs < 3 && kc >= 0 && kc < 3 && wr >= 0 && wr < 3 && wi >= 0 && wi < 3) {
                printf("Podaj nowa wartosc: ");
                scanf("%d", &nowa_wartosc);
                tablica[zb][zs][kc][wr][wi] = nowa_wartosc;
                printf("Zaktualizowano pomyslnie!\n");
            } else {
                printf("Bledne wspolrzedne! Zakres to 0-2.\n");
            }
        }
    }

    return 0;
}
