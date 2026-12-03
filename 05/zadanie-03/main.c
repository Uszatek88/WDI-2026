#include <stdio.h>

    int warunek1(int liczba) {

    int suma = 0;
    int temp = liczba;

    while (temp > 0) {
        suma += temp % 10; 
        temp /= 10;        
    }

    return (suma == liczba); 
    

int warunek2(int liczba){

    int iloczyn=1;
    int temp = liczba;

    while( temp > 0){
        iloczyn = iloczyn* temp % 10;
        temp /= 10;
    }
    return (iloczyn == liczba);

}

int main() {
    int liczba;
    int w1, w2;

    printf("Podaj liczbe: ");
    scanf("%d", &liczba);

    w1 = warunek1(liczba);
    w2 = warunek2(liczba);

    if (w1 && w2) {
        printf("Oba warunki sa spelnione\n");
    } else {
        if (w1) {
            printf("Warunek 1 jest spelniony\n");
        }
        if (w2) {
            printf("Warunek 2 jest spelniony\n");
        }
        if (!w1 && !w2) {
            printf("Zaden warunek nie jest spelniony\n");
        }
    }

    return 0;
}
