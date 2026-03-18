CC=gcc
LD=gcc
CFLAGS= --std=c99 --pedantic -Wall -W -Wmissing-prototypes
LDFLAGS=
GTKFLAGS=`pkg-config --cflags --libs gtk+-2.0`

all: puissance4

puissance4: main.o controleur.o vue.o modele.o
	$(LD) -o puissance4 main.o vue.o controleur.o modele.o  $(LDFLAGS) $(GTKFLAGS)

main.o: main.c vue.h controleur.h modele.h
	$(CC) -c main.c -o main.o $(CFLAGS) $(GTKFLAGS)

controleur.o: controleur.h controleur.c vue.h modele.h
	$(CC) -c controleur.c -o controleur.o $(CFLAGS) $(GTKFLAGS)	

vue.o: vue.h vue.c controleur.h modele.h
	$(CC) -c vue.c -o vue.o $(CFLAGS) $(GTKFLAGS)

modele.o: modele.h modele.c
	$(CC) -c modele.c -o modele.o $(CFLAGS) $(GTKFLAGS)
	
doc:
	doxygen Doxyfile

.PHONY: doc

clean:
	rm -f *.o
	rm -f puissance4
	clear