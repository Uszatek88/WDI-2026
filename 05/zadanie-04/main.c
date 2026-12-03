#include <stdio.h>
#include <ctype.h>

int main() {
    char slowo[21];
    int i;
    int licznik;
    char c;

    printf("Podaj slowo (maks. 20 znakow): ");
    scanf("%20s", slowo);

    licznik = 0;
    i = 0;
    while (slowo[i] != '\0') {
        c = tolower((unsigned char)slowo[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y') {
            licznik++;
        }
        i++;
    }

    printf("Liczba samoglosek: %d\n", licznik);

    return 0;
}
