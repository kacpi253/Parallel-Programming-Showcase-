# kompilator c
CCOMP = gcc

# konsolidator
LOADER = gcc

# opcje optymalizacji:
# wersja do debugowania
OPT = -g -DDEBUG
# wersja zoptymalizowana do mierzenia czasu
#OPT = -O3

# pliki naglowkowe
INC = -I../pomiar_czasu

# biblioteki
LIB = -L../pomiar_czasu -lpomiar_czasu -lm

# wszystko na raz
all: fork clone nowy_clone program

# zaleznosci i komendy
fork: fork.o 
	$(LOADER) $(OPT) fork.o -o fork $(LIB)

# jak uzyskac plik fork.o ?
fork.o: fork.c ../pomiar_czasu/pomiar_czasu.h
	$(CCOMP) -c $(OPT) fork.c $(INC) 

# zaleznosci i komendy
clone: clone.o 
	$(LOADER) $(OPT) clone.o -o clone $(LIB)

# jak uzyskac plik clone.o ?
clone.o: clone.c ../pomiar_czasu/pomiar_czasu.h
	$(CCOMP) -c $(OPT) clone.c $(INC) 


# zaleznosci i komendy
nowy_clone: nowy_clone.o 
	$(LOADER) $(OPT) nowy_clone.o -o nowy_clone $(LIB)

# jak uzyskac plik nowy_clone.o ?
nowy_clone.o: nowy_clone.c ../pomiar_czasu/pomiar_czasu.h
	$(CCOMP) -c $(OPT) nowy_clone.c $(INC) 


program: program.c
	$(CCOMP) program.c -o program

clean:
	rm -f *.o fork clone nowy_clone
