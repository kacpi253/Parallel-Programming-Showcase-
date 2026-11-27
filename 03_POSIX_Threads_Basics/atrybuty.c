#define _GNU_SOURCE 
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sched.h> 

// Funkcja wykonywana przez watek
void *procedura_watku(void *arg) {
    int tab[10000000] = {0};
    tab[0] = 1;       // Zapis, aby kompilator nie usunal tablicy
    tab[9999999] = 1;

    printf("\n[WATEK] Tablica 40 MB na stosie zaalokowana pomyslnie (brak Segfault)!\n");

    // 2. Pobranie atrybutow bieżącego (wlasnego) watku
    pthread_attr_t attr;
    pthread_getattr_np(pthread_self(), &attr);

    // 3. Sprawdzenie RZECZYWISTEGO rozmiaru stosu
    size_t rozmiar_stosu;
    pthread_attr_getstacksize(&attr, &rozmiar_stosu);
    printf("[WATEK] Odczytany ze struktur rozmiar stosu: %zu bajtow (okolo %zu MB)\n", 
           rozmiar_stosu, rozmiar_stosu / (1024 * 1024));

    // 4. Sprawdzenie AFINICZNOSCI (do jakiego rdzenia jestem przypisany)
    cpu_set_t cpuset;
    pthread_getaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset);
    printf("[WATEK] Jestem przypisany wylacznie do rdzeni procesora nr: ");
    for (int j = 0; j < CPU_SETSIZE; j++) {
        if (CPU_ISSET(j, &cpuset)) {
            printf("%d ", j);
        }
    }
    printf("\n");

    // Zniszczenie zmiennej atrybutow po odczytaniu
    pthread_attr_destroy(&attr);
    return NULL;
}

int main() {
    pthread_t watek;
    pthread_attr_t attr;

    printf("[MAIN] Przygotowuje wlasne atrybuty dla nowego watku...\n");
    pthread_attr_init(&attr);

    // --- USTAWIENIE 1: Zwiekszenie rozmiaru stosu ---
    // Ustawiamy az 50 MB, zeby watek przezyl alokacje tablicy 40 MB
    
    size_t nowy_stos = 50 * 1024 * 1024;
    pthread_attr_setstacksize(&attr, nowy_stos);

    // --- USTAWIENIE 2: Afiniczność (przypisanie do rdzenia nr 0) ---
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);      // Czyszczenie maski wyboru procesorow
    CPU_SET(0, &cpuset);    // Zaznaczenie tylko procesora '0'
    pthread_attr_setaffinity_np(&attr, sizeof(cpu_set_t), &cpuset);

    printf("[MAIN] Tworze watek ze stosem 50 MB, przypisany do rdzenia CPU nr 0...\n");
    pthread_create(&watek, &attr, procedura_watku, NULL);

    // Struktura z atrybutami nie jest juz potrzebna po uruchomieniu watku
    pthread_attr_destroy(&attr);

    // Oczekiwanie na zakonczenie
    pthread_join(watek, NULL);
    printf("\n[MAIN] Watek zakonczyl prace. Sukces!\n");

    return 0;
}