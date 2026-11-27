#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define ILE_MUSZE_WYPIC 3

// Tablice nazw dla rozróżnialnych zasobów (zgodnie z pkt 3)
const char *nazwy_piw[] = {"Guinness", "Żywiec", "Heineken", "Okocim", "Karlsberg", "Pilsner"};
const int l_marek = 6;

struct struktura_t { 
  int l_wkf;                  // Całkowita liczba kufli
  pthread_mutex_t *tab_kuf;   // Tablica muteksów reprezentujących kufle
  int l_kr;                   // Całkowita liczba kranów
  pthread_mutex_t *tab_kran;  // Tablica muteksów reprezentujących krany
};
struct struktura_t pub_wsk;

void * watek_klient (void * arg);

int main( void ){
  pthread_t *tab_klient;
  int *tab_klient_id;

  int l_kl, l_kf, l_kr, i;

  printf("\nLiczba klientow: "); scanf("%d", &l_kl);

  printf("\nLiczba kufli: "); scanf("%d", &l_kf);
  pub_wsk.l_wkf = l_kf;

  printf("\nLiczba kranow: "); scanf("%d", &l_kr);
  pub_wsk.l_kr = l_kr;

  tab_klient = (pthread_t *) malloc(l_kl*sizeof(pthread_t));
  tab_klient_id = (int *) malloc(l_kl*sizeof(int));
  for(i=0; i<l_kl; i++) tab_klient_id[i] = i;

  // Inicjalizacja muteksów dla każdego kufla z osobna
  pub_wsk.tab_kuf = (pthread_mutex_t *) malloc(l_kf*sizeof(pthread_mutex_t));
  for(i=0; i<l_kf; i++) pthread_mutex_init(&pub_wsk.tab_kuf[i], NULL);

  // Inicjalizacja muteksów dla każdego kranu z osobna
  pub_wsk.tab_kran = (pthread_mutex_t *) malloc(l_kr*sizeof(pthread_mutex_t));
  for(i=0; i<l_kr; i++) pthread_mutex_init(&pub_wsk.tab_kran[i], NULL);

  printf("\nOtwieramy pub (wersja z rozroznialnymi zasobami - 5.0)!\n");
  printf("Liczba wolnych kufli: %d, Liczba kranow: %d\n", l_kf, l_kr); 

  for(i=0; i<l_kl; i++){
    pthread_create(&tab_klient[i], NULL, watek_klient, &tab_klient_id[i]); 
  }
  for(i=0; i<l_kl; i++){
    pthread_join(tab_klient[i], NULL);
  }
  printf("\nZamykamy pub!\n");

  // Sprzątanie zasobów
  for(i=0; i<l_kf; i++) pthread_mutex_destroy(&pub_wsk.tab_kuf[i]);
  for(i=0; i<l_kr; i++) pthread_mutex_destroy(&pub_wsk.tab_kran[i]);
  free(pub_wsk.tab_kuf);
  free(pub_wsk.tab_kran);
  free(tab_klient);
  free(tab_klient_id);

  return 0;
}

void * watek_klient (void * arg_wsk){
  int moj_id = * ((int *)arg_wsk);
  int i_wypite, kran, kufel;
  int ile_musze_wypic = ILE_MUSZE_WYPIC;

  printf("\nKlient %d, wchodzę do pubu\n", moj_id); 
    
  for(i_wypite=0; i_wypite<ile_musze_wypic; i_wypite++){

    printf("\nKlient %d, wybieram kufel\n", moj_id); 

    // 1. WYBÓR I ZABLOKOWANIE ROZRÓŻNIALNEGO KUFLA PRZY UŻYCIU TRYLOCK
    int success_kufel = 0;
    do {
      for(int k=0; k < pub_wsk.l_wkf; k++) {
        if(pthread_mutex_trylock(&pub_wsk.tab_kuf[k]) == 0) {
          kufel = k;
          success_kufel = 1;
          break; // Mamy wolny kufel, wychodzimy z pętli for
        }
      }
      if(!success_kufel) {
        usleep(100); // Aktywne czekanie: krótka pauza przed kolejnym przeszukaniem baru
      }
    } while(!success_kufel);

    printf("\nKlient %d, wybrałem kufel nr %d\n", moj_id, kufel); 

    printf("\nKlient %d, wybieram kran\n", moj_id); 

    // 2. WYBÓR I ZABLOKOWANIE ROZRÓŻNIALNEGO KRANU PRZY UŻYCIU TRYLOCK
    int success_kran = 0;
    do {
      for(int r=0; r < pub_wsk.l_kr; r++) {
        if(pthread_mutex_trylock(&pub_wsk.tab_kran[r]) == 0) {
          kran = r;
          success_kran = 1;
          break; // Mamy wolny kran, nalewamy!
        }
      }
      if(!success_kran) {
        usleep(100); // Aktywne czekanie: wszystkie krany zajęte
      }
    } while(!success_kran);
    
    printf("\nKlient %d, nalewam z kranu %d (marka: %s)\n", 
           moj_id, kran, nazwy_piw[kran % l_marek]); 
    usleep(1000); // Symulacja czasu nalewania

    // 3. ZWOLNIENIE KRANU (Nalane - zwalniamy kran dla innych klientów!)
    pthread_mutex_unlock(&pub_wsk.tab_kran[kran]);

    // 4. PICIE PIWA (Komunikat z punktu 3 instrukcji)
    char nazwa_kufla[32];
    sprintf(nazwa_kufla, "Kufel-Bawarski-#%d", kufel);
    printf("\n>>> Klient %d, piję piwo marki %s z kufla %s <<<\n", 
           moj_id, nazwy_piw[kran % l_marek], nazwa_kufla); 

    usleep(2000); // Symulacja czasu konsumpcji

    // 5. ZWOLNIENIE KUFLA (Wypite - odkładamy kufel z powrotem na bar)
    pthread_mutex_unlock(&pub_wsk.tab_kuf[kufel]);

    printf("\nKlient %d, odkladam kufel nr %d\n", moj_id, kufel); 
  }

  printf("\nKlient %d, opuszczam pub po wypiciu %d piw\n", moj_id, ile_musze_wypic);
  return NULL;
}