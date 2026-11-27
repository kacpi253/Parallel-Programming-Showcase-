#define _GNU_SOURCE
#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sched.h>
#include <linux/sched.h>

int zmienna_globalna=0;

#define ROZMIAR_STOSU 1024*64
#define ITERACJE 100000

int funkcja_watku( void* argument )
{
  chdir("..");
  int* zmienna_lokalna = (int*) argument; // Odbieramy adres lokalnej zmiennej z main
  int i;
  
  for(i=0; i<ITERACJE; i++){
    zmienna_globalna++;
    (*zmienna_lokalna)++;
  }
  
  printf("Koniec watku: zmienna globalna = %d, zmienna lokalna = %d\n", zmienna_globalna, *zmienna_lokalna);
  return 0;
}

int main()
{
  void *stos1, *stos2;
  pid_t pid1, pid2;
  int lokalna1 = 0;
  int lokalna2 = 0;
  
  stos1 = malloc( ROZMIAR_STOSU );
  stos2 = malloc( ROZMIAR_STOSU );
  if (stos1 == 0 || stos2 == 0) {       //zabezpieczenie
    printf("Blad alokacji stosu\n");
    exit( 1 );
  }

  char cwd[256];

  getcwd(cwd, sizeof(cwd));
  printf("Katalog poczatkowy: %s\n", cwd);

  // Tworzymy wątki JEDEN PO DRUGIM bez czekania
  pid1 = clone( &funkcja_watku, (void *) stos1+ROZMIAR_STOSU, 
		 CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_VM, &lokalna1 );
  
  pid2 = clone( &funkcja_watku, (void *) stos2+ROZMIAR_STOSU, 
		 CLONE_FS | CLONE_FILES | CLONE_SIGHAND | CLONE_VM, &lokalna2 );

  // Synchronizacja - czekamy na koniec obu
  waitpid(pid1, NULL, __WCLONE);
  waitpid(pid2, NULL, __WCLONE);

  printf("Main po zakonczeniu: zmienna globalna = %d, lokalna 1 = %d, lokalna 2 = %d\n", zmienna_globalna, lokalna1, lokalna2);
  
  getcwd(cwd, sizeof(cwd));
  printf("Katalog koncowy: %s\n", cwd);
  
  free( stos1 );
  free( stos2 );
  return 0;
}