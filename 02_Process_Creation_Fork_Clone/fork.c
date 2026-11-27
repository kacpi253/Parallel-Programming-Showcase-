#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#include"pomiar_czasu.h"

int zmienna_globalna=0;

int main(){
  
  int pid, wynik, i;

  inicjuj_czas();
  
  for(i=0;i<5;i++){
    
    pid = fork(); 			
    
    if(pid==0){ 			
      
      zmienna_globalna++;

      //char arg1[] = "/bin/ls";
      //char arg2[] = ".";

      //char* arg[] = {"/bin/ls",".",NULL};
      
      //wynik=execv("./program",NULL);

      char* arg[] = {"./program", "Kacper", "Kudzia", "424834", "Proces", NULL};
      wynik=execv("./program",arg);  
       if(wynik==-1) 
           printf("Proces potomny nie wykonal programu\n"); 

      exit(0);
      
    } else {					
      
      wait(NULL);
      
    }
    
  }

  drukuj_czas();
  printf("Wartosc zmiennej globalnej: %d\n", zmienna_globalna);
}

  
inicjuj_czas(); 

  for(i=0;i<1000;i++){
    pid = fork(); 			
    if(pid==0){ 			
      zmienna_globalna++;
      exit(0);
    } else {					
      wait(NULL);
    }
  }
  
drukuj_czas(); 