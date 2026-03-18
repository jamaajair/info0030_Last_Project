CC=gcc
LD=gcc
CFLAGS=
LDFLAGS=
GTKFLAGS=`pkg-config --cflags --libs gtk+-2.0`
OBJECT= main.o vue.o controleur.o modele.o 
DOXYGEN=doxygen

all:
	cd source; make all; mv connect ../
	
rapport:
	cd rapport; make rapport

clean:
	cd source; make clean
	clear