#include <stdio.h>

#define MAX_OSOB 30

int symuluj_gre(int n, int krok, int odpadli[], int *pozostaly) {
    int obecni[MAX_OSOB];
    int liczba_obecnych;
    int idx;
    int licznik;
    int odpadlo_sztuk;
    int i;

    for(i = 0; i < n; i++) {
        obecni[i] = 1;
    }

    liczba_obecnych = n;
    idx = 0;
    odpadlo_sztuk = 0;

    while(liczba_obecnych > 1) {
        licznik = 0;
        while(1) {
            if(obecni[idx]) {
                licznik++;
                if(licznik == krok) {
                    obecni[idx] = 0;
                    odpadli[odpadlo_sztuk] = idx + 1;
                    odpadlo_sztuk++;
                    liczba_obecnych--;
                    break;
                }
            }
            idx = (idx + 1) % n;
        }

        if(liczba_obecnych > 1) {
            while(!obecni[idx]) {
                idx = (idx + 1) % n;
            }
        }
    }

    for(i = 0; i < n; i++) {
        if(obecni[i]) {
            *pozostaly = i + 1;
            break;
        }
    }

    return odpadlo_sztuk;
}

int main() {
    int n, cel;
    int krok;
    int odpadli[MAX_OSOB];
    int liczba_odpadlych;
    int pozostaly;
    int znaleziono;
    int i;

    if(scanf("%d %d", &n, &cel) != 2) {
        return 0;
    }

    if(n < 2 || n > MAX_OSOB || cel < 1 || cel > n) {
        printf("brak\n");
        return 0;
    }

    znaleziono = 0;

    for(krok = 1; krok <= n; krok++) {
        liczba_odpadlych = symuluj_gre(n, krok, odpadli, &pozostaly);
        if(pozostaly == cel) {
            znaleziono = 1;
            printf("Krok: %d\n", krok);
            printf("Odpadaja:");
            for(i = 0; i < liczba_odpadlych; i++) {
                printf(" %d", odpadli[i]);
            }
            printf("\n");
            printf("Pozostaje: %d\n", pozostaly);
            break;
        }
    }

    if(!znaleziono) {
        printf("brak\n");
    }

    return 0;
}
