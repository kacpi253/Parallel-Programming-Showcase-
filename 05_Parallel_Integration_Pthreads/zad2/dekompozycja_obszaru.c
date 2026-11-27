#include<stdio.h>
#include<pthread.h>
#include<math.h>

double funkcja ( double x );


double calka_sekw(double a, double b, double dx);

typedef struct {
  int my_id;
  double a_local;       // lewy kraniec obszaru dla tego wątku
  double b_local;       // prawy kraniec obszaru dla tego wątku
  double dx;            // wysokość trapezu


  //double calka_local;   // pole, do którego wątek wpisze swój wynik
} zadanie_watku_t;


double calka_dekompozycja_obszaru(double a, double b, double dx, int l_w);

void* calka_podobszar_w(void* arg_wsk);

double calka_dekompozycja_obszaru(double a, double b, double dx, int l_w){


  //printf("a %lf, b %lf, dx %lf\n", a, b, dx);

  double calka_suma_local = 0.0;

  // tworzenie struktur danych do obsługi wielowątkowości

  pthread_t watki[l_w];
  zadanie_watku_t zadania[l_w];
  double szerokosc_podobszaru = (b - a) / l_w;



  // tworzenie wątków

int i;
  for(i = 0; i < l_w; i++) {
    zadania[i].my_id = i;
    zadania[i].a_local = a + i * szerokosc_podobszaru;
    
    // Zabezpieczenie prawego końca dla ostatniego wątku (aby na pewno doszedł do 'b')
    if(i == l_w - 1) {
        zadania[i].b_local = b; 
    } else {
        zadania[i].b_local = a + (i + 1) * szerokosc_podobszaru;
    }
    
    zadania[i].dx = dx;
    //zadania[i].calka_local = 0.0; // Inicjalizacja pola na wynik

    pthread_create(&watki[i], NULL, calka_podobszar_w, (void *) &zadania[i]);
  }

  // oczekiwanie na zakończenie pracy wątków

  void *wynik_z_watku;
for(i = 0; i < l_w; i++) {
    // Drugi argument to już nie jest NULL. Szef "łapie" to, co zwraca pthread_exit
    pthread_join(watki[i], &wynik_z_watku); 
    
    // Rzutujemy void* na double* i wyłuskujemy wartość (*), żeby ją dodać
    calka_suma_local += *( (double*) wynik_z_watku ); 
    
    // ZWOLNIENIE PAMIĘCI - zabezpieczenie przed wyciekiem (memory leak)
    free(wynik_z_watku);
  }

  return(calka_suma_local);
}



void* calka_podobszar_w(void* arg_wsk){

 // double a_local, b_local, dx;
  // rozpakowanie danych przesłanych do wątku

  zadanie_watku_t *zadanie = (zadanie_watku_t *) arg_wsk;

  double a_local = zadanie->a_local;
  double b_local = zadanie->b_local;
  double dx = zadanie->dx;
  int my_id = zadanie->my_id;

  //int my_id; // skąd pobierany?
  printf("\nWątek %d: a_local %lf, b_local %lf, dx %lf\n", 
	 my_id, a_local, b_local, dx);

   double *wynik = (double *) malloc(sizeof(double));

   *wynik = calka_sekw(a_local, b_local, dx);


   pthread_exit((void *) wynik);
  // wywołanie zadania do wykonania: całkowanie w zadanym przedziale 
  // calka = calka_sekw(a_local, b_local, dx);
  // (trzeba także dodać prototyp na początku pliku)
  
// zadanie w funkcji calka_sekw jest równoważne obliczeniom:
//  int N_local = ceil((b_local-a_local)/dx);
//  double dx_adjust_local = (b_local-a_local)/N_local;
//  printf("a_local %lf, b_local %lf, dx_adjust_local %lf, n_local %d\n", 
//	 a_local, b_local, dx_adjust_local, N_local);
//  int i;
//  double calka = 0.0;
//  for(i=0; i<N_local; i++){
//    double x1 = a_local + i*dx_adjust_local;
//    calka += 0.5*dx_adjust_local*(funkcja(x1)+funkcja(x1+dx_adjust_local));
    //printf("i %d, x1 %lf, funkcja(x1) %lf, całka = %.15lf\n", 
    //	   i, x1, funkcja(x1), calka);
//  }
  //zadanie->calka_local = calka_sekw(a_local, b_local, dx);

  //pthread_exit(NULL);

}
