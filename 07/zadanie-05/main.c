#include <stdio.h>

#define MAX_N 12

int szukaj_podzialu(int n, const int wartosci[], int wybrani[]) {
    int polowa_grupy;
    int suma_calkowita;
    int cel_sumy;
    int i;
    int pos;
    int start_idx;
    int aktualna_suma;

    suma_calkowita = 0;
    for(i = 0; i < n; i++) {
        suma_calkowita += wartosci[i];
    }

    if(suma_calkowita % 2 != 0) {
        return 0;
    }

    polowa_grupy = n / 2;
    cel_sumy = suma_calkowita / 2;

    wybrani[0] = 0;
    aktualna_suma = wartosci[0];
    pos = 1;
    start_idx = 1;

    while(pos > 0) {
        if(pos == polowa_grupy) {
            if(aktualna_suma == cel_sumy) {
                return 1;
            }
            pos--;
            aktualna_suma -= wartosci[wybrani[pos]];
            start_idx = wybrani[pos] + 1;
        } else if(start_idx < n) {
            wybrani[pos] = start_idx;
            aktualna_suma += wartosci[start_idx];
            pos++;
            start_idx++;
        } else {
            pos--;
            if(pos == 0) {
                break;
            }
            aktualna_suma -= wartosci[wybrani[pos]];
            start_idx = wybrani[pos] + 1;
        }
    }

    return 0;
}

int main() {
    int n;
    int wartosci[MAX_N];
    int wybrani[MAX_N];
    int i;
    int znaleziono;

    if(scanf("%d", &n) != 1) {
        return 0;
    }

    if(n < 2 || n > MAX_N || n % 2 != 0) {
        printf("brak\n");
        return 0;
    }

    for(i = 0; i < n; i++) {
        if(scanf("%d", &wartosci[i]) != 1) {
            return 0;
        }
    }

    znaleziono = szukaj_podzialu(n, wartosci, wybrani);

    if(!znaleziono) {
        printf("brak\n");
    } else {
        for(i = 0; i < n / 2; i++) {
            if(i > 0) {
                printf(" ");
            }
            printf("%d", wybrani[i] + 1);
        }
        printf("\n");
    }

    return 0;
}
