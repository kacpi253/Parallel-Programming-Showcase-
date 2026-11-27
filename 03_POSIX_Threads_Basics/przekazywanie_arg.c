#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define LICZBA_WATKOW 5

// Funkcja wykonywana przez watki
void *wypisz_id(void *arg) {
    // Rzutowanie void* na int* i pobranie wartosci
    int przeslane_id = *((int *)arg);
    
    // Pobranie systemowego ID watku
    pthread_t system_id = pthread_self();
    
    printf("Watek systemowy ID: %lu | Otrzymany numer ID: %d\n", system_id, przeslane_id);
    
    return NULL;
}

int main() {
    pthread_t watki[LICZBA_WATKOW];
    int poprawne_id[LICZBA_WATKOW];
    int i;

    printf("--- TEST 1: POPRAWNE PRZEKAZYWANIE ARGUMENTOW ---\n");
    for (i = 0; i < LICZBA_WATKOW; i++) {
        poprawne_id[i] = i; // Kazdy watek ma swoja wlasna komorke pamieci z ID
        pthread_create(&watki[i], NULL, wypisz_id, &poprawne_id[i]);
    }

    // Czekanie na zakonczenie watkow
    for (i = 0; i < LICZBA_WATKOW; i++) {
        pthread_join(watki[i], NULL);
    }


    printf("\n--- TEST 2: BLEDNE PRZEKAZYWANIE ARGUMENTOW (Wyscig / Błąd synchronizacji) ---\n");
    for (i = 0; i < LICZBA_WATKOW; i++) {
        // BŁĄD: Przekazujemy adres zmiennej 'i', ktora caly czas sie zmienia w petli!
        pthread_create(&watki[i], NULL, wypisz_id, &i);
    }

    for (i = 0; i < LICZBA_WATKOW; i++) {
        pthread_join(watki[i], NULL);
    }

    return 0;
}