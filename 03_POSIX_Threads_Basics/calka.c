#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    double a;      // poczatek przedzialu dla watku
    double b;      // - koniec przedzialu dla watku
    double wynik;  //  obliczony wynik fragmentu
} DaneCalki;

// Funkcja matematyczna
double f(double x) {
    return x * x;
}

// 2. Procedura watku
void *oblicz_fragment(void *arg) {
    // Rzutowanie otrzymanego argumentu na wskaznik do naszej struktury
    DaneCalki *dane = (DaneCalki *)arg;
    
    // Obliczamy srodek fragmentu
    double srodek = (dane->a + dane->b) / 2.0;
    double szerokosc = dane->b - dane->a;
    
    // Obliczamy pole prostokata dla tego fragmentu i zapisujemy do pola "wynik"
    dane->wynik = f(srodek) * szerokosc;
    
    return NULL;
}

int main() {
    int liczba_watkow = 4;
    pthread_t watki[liczba_watkow];
    
    // Tworzymy tablice struktur - kazdy watek dostanie swoja wlasna!
    DaneCalki struktury_watkow[liczba_watkow]; 
    
    double poczatek_calki = 0.0;
    double koniec_calki = 10.0;
    
    // Dzielimy glowny przedzial na rowne kawalki dla kazdego watku
    double szerokosc_fragmentu = (koniec_calki - poczatek_calki) / liczba_watkow;
    
    printf("--- OBLICZANIE CALKI (SZKIELET LAB 5) ---\n");
    
    // 3. Rozdzielanie pracy
    for (int i = 0; i < liczba_watkow; i++) {
        struktury_watkow[i].a = poczatek_calki + i * szerokosc_fragmentu;
        struktury_watkow[i].b = struktury_watkow[i].a + szerokosc_fragmentu;
        struktury_watkow[i].wynik = 0.0;
        
        printf("Watek %d liczy przedzial: od %f do %f\n", i, struktury_watkow[i].a, struktury_watkow[i].b);
        
        // wskaznik na struk
        pthread_create(&watki[i], NULL, oblicz_fragment, &struktury_watkow[i]);
    }
    
    // 4. Oczekiwanie na zakonczenie i sumowanie
    double suma_calkowita = 0.0;
    for (int i = 0; i < liczba_watkow; i++) {
        pthread_join(watki[i], NULL);
        
        // wynik
        suma_calkowita += struktury_watkow[i].wynik; 
    }
    
    printf("\nZsumowany wynik ze wszystkich watkow (Calka): %f\n", suma_calkowita);
    
    return 0;
}