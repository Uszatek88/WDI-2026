#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int z, y, x;
    int tablica[10][10][10];

    srand((unsigned int)time(NULL));

    for(z = 0; z < 10; z++) {
        for(y = 0; y < 10; y++) {
            for(x = 0; x < 10; x++) {
                tablica[z][y][x] = rand() % 10;
            }
        }
    }

    for(z = 0; z < 10; z++) {
        printf("\nWarstwa %d:\n\n", z + 1);
        for(y = 0; y < 10; y++) {
            printf("|");
            for(x = 0; x < 10; x++) {
                printf("%d|", tablica[z][y][x]);
            }
            printf("\n");
        }
    }

    return 0;
}
