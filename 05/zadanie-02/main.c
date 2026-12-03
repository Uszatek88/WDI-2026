#include <stdio.h>

void int_na_napis(int liczba, char str[]) {
    int i;
    int j;
    int ujemna;
    char temp;

    i = 0;
    ujemna = 0;

    if (liczba == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }

    if (liczba < 0) {
        ujemna = 1;
        liczba = -liczba;
    }

    while (liczba > 0) {
        str[i] = (liczba % 10) + '0';
        liczba /= 10;
        i++;
    }

    if (ujemna) {
        str[i] = '-';
        i++;
    }

    str[i] = '\0';

    j = 0;
    i = i - 1;
    while (j < i) {
        temp = str[j];
        str[j] = str[i];
        str[i] = temp;
        j++;
        i--;
    }
}

int main() {
    int liczba;
    char wynik[100];

    printf("Podaj liczbe calkowita do konwersji: ");
    scanf("%d", &liczba);

    int_na_napis(liczba, wynik);

    printf("Przekonwertowany lancuch znakow: %s\n", wynik);

    return 0;
}
