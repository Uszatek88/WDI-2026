#include <stdio.h>
#include <stdlib.h>

struct Punkt {
    int x;
    int y;
};

int odleglosc_miejska(struct Punkt p1, struct Punkt p2) {
    int dx;
    int dy;

    dx = abs(p1.x - p2.x);
    dy = abs(p1.y - p2.y);

    return dx + dy;
}

int main() {
    struct Punkt p1, p2;
    int wynik;

    do {
        printf("Podaj wspolrzedne punktu 1 (x y w zakresie -1000 do 1000): ");
        scanf("%d %d", &p1.x, &p1.y);
    } while(p1.x < -1000 || p1.x > 1000 || p1.y < -1000 || p1.y > 1000);

    do {
        printf("Podaj wspolrzedne punktu 2 (x y w zakresie -1000 do 1000): ");
        scanf("%d %d", &p2.x, &p2.y);
    } while(p2.x < -1000 || p2.x > 1000 || p2.y < -1000 || p2.y > 1000);

    wynik = odleglosc_miejska(p1, p2);

    printf("Odleglosc miejska miedzy punktami (%d, %d) i (%d, %d) wynosi: %d\n",
           p1.x, p1.y, p2.x, p2.y, wynik);

    return 0;
}
