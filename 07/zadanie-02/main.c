#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void zamien_na_kod4(int liczba, char kod[5]) {
    kod[0] = (char)((liczba / 1000) % 10 + '0');
    kod[1] = (char)((liczba / 100) % 10 + '0');
    kod[2] = (char)((liczba / 10) % 10 + '0');
    kod[3] = (char)(liczba % 10 + '0');
    kod[4] = '\0';
}

void ocen_probe(const char kod[5], const char proba[5], int *x, int *y) {
    int i, j;
    int uzyty_kod[4];
    int uzyty_proba[4];

    *x = 0;
    *y = 0;

    for(i = 0; i < 4; i++) {
        uzyty_kod[i] = 0;
        uzyty_proba[i] = 0;
    }

    for(i = 0; i < 4; i++) {
        if(proba[i] == kod[i]) {
            (*x)++;
            uzyty_kod[i] = 1;
            uzyty_proba[i] = 1;
        }
    }

    for(i = 0; i < 4; i++) {
        if(!uzyty_proba[i]) {
            for(j = 0; j < 4; j++) {
                if(!uzyty_kod[j] && proba[i] == kod[j]) {
                    (*y)++;
                    uzyty_kod[j] = 1;
                    break;
                }
            }
        }
    }
}

int main() {
    int wylosowana;
    char kod[5];
    char proba[5];
    int proby;
    int x, y;

    srand((unsigned int)time(NULL));
    wylosowana = rand() % 10000;
    zamien_na_kod4(wylosowana, kod);
    proby = 0;

    while(1) {
        printf("Podaj kod (4 cyfry): ");
        if(scanf("%4s", proba) != 1) {
            break;
        }

        proby++;
        ocen_probe(kod, proba, &x, &y);
        printf("%d | %d\n", x, y);

        if(x == 4) {
            printf("Wygrana! Kod odgadniety w probach: %d\n", proby);
            break;
        }
    }

    return 0;
}
