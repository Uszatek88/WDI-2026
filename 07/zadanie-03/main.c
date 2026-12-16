#include <stdio.h>

int main() {
    int masa;
    int odwazniki[4];
    int lewa[4], prawa[4];
    int ile_lewych, ile_prawych;
    int i, reszta;

    odwazniki[0] = 1;
    odwazniki[1] = 3;
    odwazniki[2] = 9;
    odwazniki[3] = 27;

    ile_lewych = 0;
    ile_prawych = 0;

    do {
        printf("Podaj mase przedmiotu (1-40): ");
        scanf("%d", &masa);
    } while (masa < 1 || masa > 40);

    for (i = 0; i < 4; i++) {
        reszta = masa % 3;
        masa = masa / 3;

        if (reszta == 1) {
            prawa[ile_prawych] = odwazniki[i];
            ile_prawych++;
        } else if (reszta == 2) {
            lewa[ile_lewych] = odwazniki[i];
            ile_lewych++;
            masa++;
        }
    }

    printf("Lewa: ");
    if (ile_lewych == 0) {
        printf("brak");
    } else {
        for (i = 0; i < ile_lewych; i++) {
            printf("%d", lewa[i]);
            if (i < ile_lewych - 1) {
                printf(", ");
            }
        }
    }
    printf("\n");

    printf("Prawa: ");
    if (ile_prawych == 0) {
        printf("brak");
    } else {
        for (i = 0; i < ile_prawych; i++) {
            printf("%d", prawa[i]);
            if (i < ile_prawych - 1) {
                printf(", ");
            }
        }
    }
    printf("\n");

    printf("Liczba odwaznikow: %d\n", ile_lewych + ile_prawych);

    return 0;
}
