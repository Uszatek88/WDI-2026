#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int sekretna;
    int propozycja;
    int proby;

    srand((unsigned int)time(NULL));
    sekretna = rand() % 100 + 1;
    proby = 0;

    while(1) {
        printf("Podaj liczbe (1-100): ");
        if(scanf("%d", &propozycja) != 1) {
            break;
        }

        if(propozycja < 1 || propozycja > 100) {
            printf("liczba poza zakresem\n");
            continue;
        }

        proby++;

        if(propozycja < sekretna) {
            printf("wieksza\n");
        } else if(propozycja > sekretna) {
            printf("mniejsza\n");
        } else {
            printf("trafiono; liczba prob: %d\n", proby);
            break;
        }
    }

    return 0;
}
