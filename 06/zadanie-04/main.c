#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PILKARZY 20
#define MAX_DRUZYN 4
#define MAX_W_DRUZYNIE 5
#define MAX_MECZOW 6

enum Kategoria {
    TRAMPKARZ,
    JUNIOR,
    SENIOR
};

enum StanMeczu {
    ZAPLANOWANY,
    ROZEGRANY,
    ODWOLANY
};

enum Rezultat {
    WYGRANA,
    PRZEGRANA,
    REMIS
};

struct Pilkarz {
    int aktywny;
    char imie[30];
    char nazwisko[30];
    int wiek;
    enum Kategoria kategoria;
    int id_druzyny;
};

struct Druzyna {
    int aktywna;
    char nazwa[40];
    enum Kategoria kategoria;
    int pilkarze[MAX_W_DRUZYNIE];
    int liczba_pilkarzy;
};

struct WynikMeczu {
    int gole_gospodarz;
    int gole_gosc;
    enum Rezultat rezultat_gospodarza;
};

union SzczegolyMeczu {
    struct WynikMeczu wynik;
    char powod_odwolania[100];
};

struct Mecz {
    int aktywny;
    int id_gospodarz;
    int id_gosc;
    enum StanMeczu stan;
    union SzczegolyMeczu szczegoly;
};

struct Liga {
    int utworzona;
    char nazwa[40];
    enum Kategoria kategoria;
    int druzyny[MAX_DRUZYN];
    int liczba_druzyn;
    struct Mecz mecze[MAX_MECZOW];
    int liczba_meczow;
};

enum Kategoria ustal_kategorie(int wiek) {
    if(wiek >= 10 && wiek <= 14) {
        return TRAMPKARZ;
    } else if(wiek >= 15 && wiek <= 18) {
        return JUNIOR;
    }
    return SENIOR;
}

const char* nazwa_kategorii(enum Kategoria k) {
    if(k == TRAMPKARZ) return "TRAMPKARZ";
    if(k == JUNIOR) return "JUNIOR";
    return "SENIOR";
}

const char* nazwa_rezultatu(enum Rezultat r) {
    if(r == WYGRANA) return "WYGRANA";
    if(r == PRZEGRANA) return "PRZEGRANA";
    return "REMIS";
}

void wypisz_pilkarza(struct Pilkarz p, int id) {
    printf("[%d] %s %s | Wiek: %d | Kat: %s | Druzyna ID: %s\n",
           id, p.imie, p.nazwisko, p.wiek, nazwa_kategorii(p.kategoria),
           p.id_druzyny == -1 ? "Brak" : "Przypisany");
}

void wypisz_druzyne(struct Druzyna d, int id, struct Pilkarz baza_pilkarzy[]) {
    int i;
    int pid;

    printf("[%d] Druzyna: %s | Kat: %s | Pilkarze (%d/%d):\n",
           id, d.nazwa, nazwa_kategorii(d.kategoria), d.liczba_pilkarzy, MAX_W_DRUZYNIE);
    for(i = 0; i < d.liczba_pilkarzy; i++) {
        pid = d.pilkarze[i];
        printf("    - [%d] %s %s (%d lat)\n", pid, baza_pilkarzy[pid].imie,
               baza_pilkarzy[pid].nazwisko, baza_pilkarzy[pid].wiek);
    }
}

void wypisz_mecz(struct Mecz m, int id, struct Druzyna baza_druzyn[]) {
    printf("Mecz #%d: %s vs %s -> ", id + 1,
           baza_druzyn[m.id_gospodarz].nazwa, baza_druzyn[m.id_gosc].nazwa);

    if(m.stan == ZAPLANOWANY) {
        printf("ZAPLANOWANY\n");
    } else if(m.stan == ROZEGRANY) {
        printf("ROZEGRANY | Wynik: %d:%d (Gospodarz: %s)\n",
               m.szczegoly.wynik.gole_gospodarz,
               m.szczegoly.wynik.gole_gosc,
               nazwa_rezultatu(m.szczegoly.wynik.rezultat_gospodarza));
    } else if(m.stan == ODWOLANY) {
        printf("ODWOLANY | Powod: %s\n", m.szczegoly.powod_odwolania);
    }
}

void demo_etapy_poczatkowe() {
    struct Pilkarz p_demo;
    struct Druzyna d_demo;
    struct Druzyna d_demo2;
    struct Druzyna tab_demo[2];
    struct Mecz m_roz, m_odw;

    printf("=== DEMONSTRACJA ETAPOW 1 I 2 ===\n");

    strcpy(p_demo.imie, "Jan");
    strcpy(p_demo.nazwisko, "Kowalski");
    p_demo.wiek = 16;
    p_demo.kategoria = ustal_kategorie(p_demo.wiek);
    p_demo.id_druzyny = 0;
    p_demo.aktywny = 1;

    strcpy(d_demo.nazwa, "Orly Warszawa");
    d_demo.kategoria = JUNIOR;
    d_demo.pilkarze[0] = 0;
    d_demo.liczba_pilkarzy = 1;
    d_demo.aktywna = 1;

    strcpy(d_demo2.nazwa, "Sokol Krakow");
    d_demo2.kategoria = JUNIOR;
    d_demo2.liczba_pilkarzy = 0;
    d_demo2.aktywna = 1;

    tab_demo[0] = d_demo;
    tab_demo[1] = d_demo2;

    printf("Przykladowy pilkarz:\n");
    wypisz_pilkarza(p_demo, 0);
    printf("Przykladowa druzyna: %s (Kat: %s)\n", d_demo.nazwa, nazwa_kategorii(d_demo.kategoria));

    m_roz.id_gospodarz = 0;
    m_roz.id_gosc = 1;
    m_roz.stan = ROZEGRANY;
    m_roz.szczegoly.wynik.gole_gospodarz = 3;
    m_roz.szczegoly.wynik.gole_gosc = 1;
    m_roz.szczegoly.wynik.rezultat_gospodarza = WYGRANA;

    m_odw.id_gospodarz = 1;
    m_odw.id_gosc = 0;
    m_odw.stan = ODWOLANY;
    strcpy(m_odw.szczegoly.powod_odwolania, "Zalane boisko po ulewie");

    wypisz_mecz(m_roz, 0, tab_demo);
    wypisz_mecz(m_odw, 1, tab_demo);
    printf("=================================\n\n");
}

int main() {
    struct Pilkarz pilkarze[MAX_PILKARZY];
    struct Druzyna druzyny[MAX_DRUZYN];
    struct Liga liga;
    int i, j, k;
    int opcja, sub;
    int id, id2, wiek, kat_wybor;
    int wolny_slot, znaleziono;
    int g1, g2;
    struct Mecz temp_mecz;

    srand((unsigned int)time(NULL));

    for(i = 0; i < MAX_PILKARZY; i++) {
        pilkarze[i].aktywny = 0;
        pilkarze[i].id_druzyny = -1;
    }
    for(i = 0; i < MAX_DRUZYN; i++) {
        druzyny[i].aktywna = 0;
        druzyny[i].liczba_pilkarzy = 0;
    }
    liga.utworzona = 0;
    liga.liczba_druzyn = 0;
    liga.liczba_meczow = 0;

    demo_etapy_poczatkowe();

    while(1) {
        printf("\n=== SYSTEM EWIDENCJI LIGI PILKARSKIEJ ===\n");
        printf("1. Zarzadzanie pilkarzami (dodaj/edytuj/usun/lista)\n");
        printf("2. Zarzadzanie druzynami (utworz/dodaj pilkarza/usun pilkarza/lista)\n");
        printf("3. Utworz lige i wygeneruj terminarz meczow\n");
        printf("4. Rozegraj lub odwolaj mecz\n");
        printf("5. Wyswietl terminarz i wyniki ligi\n");
        printf("0. Wyjscie\n");
        printf("Wybierz opcje: ");
        scanf("%d", &opcja);

        if(opcja == 0) {
            break;
        }

        if(opcja == 1) {
            printf("\n--- PILKARZE ---\n");
            printf("1. Dodaj pilkarza\n");
            printf("2. Edytuj pilkarza\n");
            printf("3. Usun pilkarza\n");
            printf("4. Wyswietl wszystkich pilkarzy\n");
            printf("Wybor: ");
            scanf("%d", &sub);

            if(sub == 1) {
                wolny_slot = -1;
                for(i = 0; i < MAX_PILKARZY; i++) {
                    if(!pilkarze[i].aktywny) {
                        wolny_slot = i;
                        break;
                    }
                }
                if(wolny_slot == -1) {
                    printf("BLAD: Osiagnieto limit %d pilkarzy!\n", MAX_PILKARZY);
                } else {
                    printf("Imie: ");
                    scanf("%29s", pilkarze[wolny_slot].imie);
                    printf("Nazwisko: ");
                    scanf("%29s", pilkarze[wolny_slot].nazwisko);
                    do {
                        printf("Wiek (minimum 10 lat): ");
                        scanf("%d", &wiek);
                    } while(wiek < 10);

                    pilkarze[wolny_slot].wiek = wiek;
                    pilkarze[wolny_slot].kategoria = ustal_kategorie(wiek);
                    pilkarze[wolny_slot].id_druzyny = -1;
                    pilkarze[wolny_slot].aktywny = 1;
                    printf("Dodano pilkarza o ID %d (kategoria: %s).\n",
                           wolny_slot, nazwa_kategorii(pilkarze[wolny_slot].kategoria));
                }
            } else if(sub == 2) {
                printf("Podaj ID pilkarza do edycji (0-%d): ", MAX_PILKARZY - 1);
                scanf("%d", &id);
                if(id < 0 || id >= MAX_PILKARZY || !pilkarze[id].aktywny) {
                    printf("BLAD: Nieprawidlowe ID pilkarza.\n");
                } else {
                    printf("Nowe imie: ");
                    scanf("%29s", pilkarze[id].imie);
                    printf("Nowe nazwisko: ");
                    scanf("%29s", pilkarze[id].nazwisko);
                    do {
                        printf("Nowy wiek (min 10): ");
                        scanf("%d", &wiek);
                    } while(wiek < 10);

                    if(pilkarze[id].id_druzyny != -1 &&
                       ustal_kategorie(wiek) != druzyny[pilkarze[id].id_druzyny].kategoria) {
                        printf("BLAD: Zmiana wieku zmienilaby kategorie pilkarza, ktory jest juz w druzynie!\n");
                    } else {
                        pilkarze[id].wiek = wiek;
                        pilkarze[id].kategoria = ustal_kategorie(wiek);
                        printf("Zaktualizowano dane pilkarza.\n");
                    }
                }
            } else if(sub == 3) {
                printf("Podaj ID pilkarza do usuniecia (0-%d): ", MAX_PILKARZY - 1);
                scanf("%d", &id);
                if(id < 0 || id >= MAX_PILKARZY || !pilkarze[id].aktywny) {
                    printf("BLAD: Nieprawidlowe ID pilkarza.\n");
                } else if(pilkarze[id].id_druzyny != -1) {
                    printf("BLAD: Pilkarz jest przypisany do druzyny (ID %d). Najpierw usun go z druzyny!\n",
                           pilkarze[id].id_druzyny);
                } else {
                    pilkarze[id].aktywny = 0;
                    printf("Pilkarz zostal usuniety z systemu.\n");
                }
            } else if(sub == 4) {
                znaleziono = 0;
                for(i = 0; i < MAX_PILKARZY; i++) {
                    if(pilkarze[i].aktywny) {
                        wypisz_pilkarza(pilkarze[i], i);
                        znaleziono = 1;
                    }
                }
                if(!znaleziono) printf("Brak pilkarzy w bazie.\n");
            }
        } else if(opcja == 2) {
            printf("\n--- DRUZYNY ---\n");
            printf("1. Utworz druzyne\n");
            printf("2. Dodaj pilkarza do druzyny\n");
            printf("3. Usun pilkarza z druzyny\n");
            printf("4. Wyswietl druzyny\n");
            printf("Wybor: ");
            scanf("%d", &sub);

            if(sub == 1) {
                wolny_slot = -1;
                for(i = 0; i < MAX_DRUZYN; i++) {
                    if(!druzyny[i].aktywna) {
                        wolny_slot = i;
                        break;
                    }
                }
                if(wolny_slot == -1) {
                    printf("BLAD: Osiagnieto limit %d druzyn!\n", MAX_DRUZYN);
                } else {
                    printf("Nazwa druzyny (bez spacji): ");
                    scanf("%39s", druzyny[wolny_slot].nazwa);
                    do {
                        printf("Kategoria (0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR): ");
                        scanf("%d", &kat_wybor);
                    } while(kat_wybor < 0 || kat_wybor > 2);

                    druzyny[wolny_slot].kategoria = (enum Kategoria)kat_wybor;
                    druzyny[wolny_slot].liczba_pilkarzy = 0;
                    druzyny[wolny_slot].aktywna = 1;
                    printf("Utworzono druzyne o ID %d.\n", wolny_slot);
                }
            } else if(sub == 2) {
                printf("Podaj ID druzyny (0-%d): ", MAX_DRUZYN - 1);
                scanf("%d", &id);
                printf("Podaj ID pilkarza (0-%d): ", MAX_PILKARZY - 1);
                scanf("%d", &id2);

                if(id < 0 || id >= MAX_DRUZYN || !druzyny[id].aktywna) {
                    printf("BLAD: Nieprawidlowe ID druzyny.\n");
                } else if(id2 < 0 || id2 >= MAX_PILKARZY || !pilkarze[id2].aktywny) {
                    printf("BLAD: Nieprawidlowe ID pilkarza.\n");
                } else if(pilkarze[id2].id_druzyny != -1) {
                    printf("BLAD: Pilkarz nalezy juz do innej druzyny!\n");
                } else if(pilkarze[id2].kategoria != druzyny[id].kategoria) {
                    printf("BLAD: Niezgodnosc kategorii wiekowych (%s vs %s)!\n",
                           nazwa_kategorii(pilkarze[id2].kategoria),
                           nazwa_kategorii(druzyny[id].kategoria));
                } else if(druzyny[id].liczba_pilkarzy >= MAX_W_DRUZYNIE) {
                    printf("BLAD: Druzyna jest pelna (maks. %d pilkarzy)!\n", MAX_W_DRUZYNIE);
                } else {
                    druzyny[id].pilkarze[druzyny[id].liczba_pilkarzy] = id2;
                    druzyny[id].liczba_pilkarzy++;
                    pilkarze[id2].id_druzyny = id;
                    printf("Dodano pilkarza do druzyny.\n");
                }
            } else if(sub == 3) {
                printf("Podaj ID druzyny (0-%d): ", MAX_DRUZYN - 1);
                scanf("%d", &id);
                printf("Podaj ID pilkarza do usuniecia z druzyny: ");
                scanf("%d", &id2);

                if(id < 0 || id >= MAX_DRUZYN || !druzyny[id].aktywna) {
                    printf("BLAD: Nieprawidlowe ID druzyny.\n");
                } else {
                    znaleziono = -1;
                    for(i = 0; i < druzyny[id].liczba_pilkarzy; i++) {
                        if(druzyny[id].pilkarze[i] == id2) {
                            znaleziono = i;
                            break;
                        }
                    }
                    if(znaleziono == -1) {
                        printf("BLAD: Tego pilkarza nie ma w tej druzynie.\n");
                    } else {
                        for(i = znaleziono; i < druzyny[id].liczba_pilkarzy - 1; i++) {
                            druzyny[id].pilkarze[i] = druzyny[id].pilkarze[i + 1];
                        }
                        druzyny[id].liczba_pilkarzy--;
                        pilkarze[id2].id_druzyny = -1;
                        printf("Usunieto pilkarza z druzyny.\n");
                    }
                }
            } else if(sub == 4) {
                znaleziono = 0;
                for(i = 0; i < MAX_DRUZYN; i++) {
                    if(druzyny[i].aktywna) {
                        wypisz_druzyne(druzyny[i], i, pilkarze);
                        znaleziono = 1;
                    }
                }
                if(!znaleziono) printf("Brak druzyn w bazie.\n");
            }
        } else if(opcja == 3) {
            printf("\n--- TWORZENIE LIGI ---\n");
            printf("Nazwa ligi (bez spacji): ");
            scanf("%39s", liga.nazwa);
            do {
                printf("Wybierz kategorie ligi (0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR): ");
                scanf("%d", &kat_wybor);
            } while(kat_wybor < 0 || kat_wybor > 2);

            liga.kategoria = (enum Kategoria)kat_wybor;
            liga.liczba_druzyn = 0;
            liga.liczba_meczow = 0;

            for(i = 0; i < MAX_DRUZYN; i++) {
                if(druzyny[i].aktywna && druzyny[i].kategoria == liga.kategoria) {
                    liga.druzyny[liga.liczba_druzyn] = i;
                    liga.liczba_druzyn++;
                }
            }

            if(liga.liczba_druzyn < 2) {
                printf("BLAD: Za malo druzyn w kategorii %s (minimum 2, znaleziono %d).\n",
                       nazwa_kategorii(liga.kategoria), liga.liczba_druzyn);
                liga.utworzona = 0;
            } else {
                for(i = 0; i < liga.liczba_druzyn; i++) {
                    for(j = i + 1; j < liga.liczba_druzyn; j++) {
                        liga.mecze[liga.liczba_meczow].aktywny = 1;
                        liga.mecze[liga.liczba_meczow].id_gospodarz = liga.druzyny[i];
                        liga.mecze[liga.liczba_meczow].id_gosc = liga.druzyny[j];
                        liga.mecze[liga.liczba_meczow].stan = ZAPLANOWANY;
                        liga.liczba_meczow++;
                    }
                }

                for(i = liga.liczba_meczow - 1; i > 0; i--) {
                    k = rand() % (i + 1);
                    temp_mecz = liga.mecze[i];
                    liga.mecze[i] = liga.mecze[k];
                    liga.mecze[k] = temp_mecz;
                }

                liga.utworzona = 1;
                printf("Utworzono lige '%s' (%s). Druzyn: %d, wygenerowano meczow: %d.\n",
                       liga.nazwa, nazwa_kategorii(liga.kategoria),
                       liga.liczba_druzyn, liga.liczba_meczow);
            }
        } else if(opcja == 4) {
            if(!liga.utworzona) {
                printf("BLAD: Najpierw utworz lige i wygeneruj mecze!\n");
            } else {
                printf("\nPodaj numer meczu (1-%d): ", liga.liczba_meczow);
                scanf("%d", &id);
                id--;

                if(id < 0 || id >= liga.liczba_meczow) {
                    printf("BLAD: Nieprawidlowy numer meczu.\n");
                } else if(liga.mecze[id].stan != ZAPLANOWANY) {
                    printf("BLAD: Ten mecz ma juz ustalony stan koncowy (ROZEGRANY lub ODWOLANY)!\n");
                } else {
                    printf("1. Wpisz wynik meczu\n");
                    printf("2. Odwolaj mecz\n");
                    printf("Wybor: ");
                    scanf("%d", &sub);

                    if(sub == 1) {
                        do {
                            printf("Gole gospodarza (%s): ", druzyny[liga.mecze[id].id_gospodarz].nazwa);
                            scanf("%d", &g1);
                        } while(g1 < 0);

                        do {
                            printf("Gole goscia (%s): ", druzyny[liga.mecze[id].id_gosc].nazwa);
                            scanf("%d", &g2);
                        } while(g2 < 0);

                        liga.mecze[id].stan = ROZEGRANY;
                        liga.mecze[id].szczegoly.wynik.gole_gospodarz = g1;
                        liga.mecze[id].szczegoly.wynik.gole_gosc = g2;

                        if(g1 > g2) {
                            liga.mecze[id].szczegoly.wynik.rezultat_gospodarza = WYGRANA;
                        } else if(g1 < g2) {
                            liga.mecze[id].szczegoly.wynik.rezultat_gospodarza = PRZEGRANA;
                        } else {
                            liga.mecze[id].szczegoly.wynik.rezultat_gospodarza = REMIS;
                        }
                        printf("Zapisano wynik meczu.\n");
                    } else if(sub == 2) {
                        liga.mecze[id].stan = ODWOLANY;
                        printf("Podaj powod odwolania (bez spacji, np. Deszcz): ");
                        scanf("%99s", liga.mecze[id].szczegoly.powod_odwolania);
                        printf("Mecz zostal odwolany.\n");
                    }
                }
            }
        } else if(opcja == 5) {
            if(!liga.utworzona) {
                printf("BLAD: Liga nie zostala jeszcze utworzona.\n");
            } else {
                printf("\n=== LIGA: %s (%s) ===\n", liga.nazwa, nazwa_kategorii(liga.kategoria));
                for(i = 0; i < liga.liczba_meczow; i++) {
                    wypisz_mecz(liga.mecze[i], i, druzyny);
                }
            }
        }
    }

    return 0;
}
