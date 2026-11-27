#define _GNU_SOURCE
#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>

#include <sys/types.h>
#include <sys/wait.h>
#include <sched.h>
#include <linux/sched.h>
#include <signal.h>
#include <string.h>
#include "pomiar_czasu.h"

int zmienna_globalna=0;

#define ROZMIAR_STOSU 1024*1024*2

int funkcja_watku( void* argument )
{

  printf("Watek wystartowal, probuje zapelnic 1 MB na stosie 64 kB...\n");

  // Tablica 1 MB na stosie watku
  char zapychacz[1024 * 1024]; 

  // Wymuszenie fizycznego zapisu do kazdego bajtu tablicy
  memset(zapychacz, 'A', sizeof(zapychacz));

  zmienna_globalna++;

   int wynik; 
    char* arg[] = {"./program", "Kacper", "Kudzia", "424834", "Watek", NULL};

   //wynik=execv("./program",arg); 

   if(wynik==-1) {
    printf("Proces potomny nie wykonal programu\n"); 
   }
  return 0;
}

int main()
{

  void *stos;
  pid_t pid;
  int i; 
  
  stos = malloc( ROZMIAR_STOSU );
  if (stos == 0) {
    printf("Proces nadrzędny - blad alokacji stosu\n");
    exit( 1 );
  }

  inicjuj_czas();   //in czasu

  for(i=0;i<5;i++){

   // pid = clone( &funkcja_watku, (void *) stos+ROZMIAR_STOSU, 
		// CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_VM, 0 );
   // waitpid(pid, NULL, __WCLONE);

    pid = clone(&funkcja_watku, (void *) stos+ROZMIAR_STOSU, SIGCHLD, 0);
    wait(NULL);

    //pid = clone(&funkcja_watku, (void *) stos + ROZMIAR_STOSU, 
    //CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_VM, 0);

// ZMIANA: odbieramy kod wyjscia watku
//int status;
//waitpid(pid, &status, __WCLONE);
  }

  drukuj_czas();
  printf("Wartosc zmiennej globalnej: %d\n", zmienna_globalna); //z

  free( stos );
}
