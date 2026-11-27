#include<stdlib.h>
#include<stdio.h>
#include <time.h>
#include<pthread.h>
#include <unistd.h>

#define ILE_MUSZE_WYPIC 3333   //dodalem duza wartosc


// zasoby pubu
int l_kf_global;          // Aktualna liczba kufli na barze
int pocz_l_kf;            // Początkowa liczba kufli (do weryfikacji błędu)
pthread_mutex_t muteks = PTHREAD_MUTEX_INITIALIZER; // Muteks chroniący kufle


void * watek_klient (void * arg);

int main( void ){

  pthread_t *tab_klient;
  int *tab_klient_id;

  int l_kl, l_kf, l_kr, i;

  printf("\nLiczba klientow: "); scanf("%d", &l_kl);

  printf("\nLiczba kufli: "); scanf("%d", &l_kf);

  // Przekazweni liczby z klaw do globalnej                 *
  l_kf_global = l_kf;       
  pocz_l_kf = l_kf; // Zapamiętanie stanu z początku


  //printf("\nLiczba kranow: "); scanf("%d", &l_kr);
  l_kr = 1000000000; // wystarczająco dużo, żeby nie było rywalizacji 

  tab_klient = (pthread_t *) malloc(l_kl*sizeof(pthread_t));
  tab_klient_id = (int *) malloc(l_kl*sizeof(int));
  for(i=0;i<l_kl;i++) tab_klient_id[i]=i;


  printf("\nOtwieramy pub (simple)!\n");
  printf("\nLiczba wolnych kufli %d\n", l_kf); 

  for(i=0;i<l_kl;i++){
    pthread_create(&tab_klient[i], NULL, watek_klient, &tab_klient_id[i]); 
  }
  for(i=0;i<l_kl;i++){
    pthread_join( tab_klient[i], NULL);
  }

  //dodanie sprawdzenia bledu
  printf("\nZamykamy pub! Kufle na poczatku: %d, na koncu: %d\n", pocz_l_kf, l_kf_global);
  if (pocz_l_kf != l_kf_global) {
      printf("[BLAD] Kufle zginely lub sie rozmnozyly (WYSCIG)!\n");
  } else {
      printf("[SUKCES] Stan kufli sie zgadza.\n");
  }
  
  free(tab_klient);
  free(tab_klient_id);
}



void * watek_klient (void * arg_wsk){

  int moj_id = * ((int *)arg_wsk);

  int i, j, kufel, result;
  int ile_musze_wypic = ILE_MUSZE_WYPIC;

  long int wykonana_praca = 0;



 // printf("\nKlient %d, wchodzę do pubu\n", moj_id);        //zakoment
    
  for(i=0; i<ile_musze_wypic; i++){

  //  printf("\nKlient %d, wybieram kufel\n", moj_id);          //zakomen
    

  // Pętla pobierania kufla i aktywne czekanie          *
  int success = 0;


  do {
    // pthread_mutex_trylock zwraca 0, gdy udało się zająć muteks
    // Jeśli muteks jest zajęty, zwraca kod błędu EBUSY i nie blokuje wątku!
    if (pthread_mutex_trylock(&muteks) == 0) {
        if (l_kf_global > 0) {
            l_kf_global--; // Pobranie kufla
            success = 1;
        }
        pthread_mutex_unlock(&muteks); // Zwolnienie sekcji
    }

   
    if (success == 0) {
        wykonana_praca++; // do_something_else_or_nothing()
    }
} while (success == 0);

    //Warunek pobrania kufla z "pustego baru"               *
    if (success == 1 && l_kf_global < 0) {
    printf("[BLAD] Klient pobral kufel, ale na barze jest %d!\n", l_kf_global);
    }


    j=0;
   // printf("\nKlient %d, nalewam z kranu %d\n", moj_id, j); //zakomen
   // usleep(30);
    
   // printf("\nKlient %d, pije\n", moj_id); 
   // nanosleep((struct timespec[]){{0, 50000000L}}, NULL);
    
   // printf("\nKlient %d, odkladam kufel\n", moj_id); 


   //Oddanie kufla również za pomocą muteksu             *
   pthread_mutex_lock(&muteks);
   l_kf_global++;
   pthread_mutex_unlock(&muteks);
    
  }

  printf("\nKlient %d, wychodzę z pubu; wykonana praca %ld\n",            //zakome
	 moj_id, wykonana_praca); 
    
  return(NULL);
} 


