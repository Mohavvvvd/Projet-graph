CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g
LDLIBS = -lm

OBJS = GrapheMatrice.o GrapheListe.o GrapheValueMatrice.o GrapheValueListe.o \
       parcours.o plus_courts_chemins.o main.o

graphes: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

GrapheMatrice.o: GrapheMatrice.h
GrapheListe.o: GrapheListe.h
GrapheValueMatrice.o: GrapheValueMatrice.h
GrapheValueListe.o: GrapheValueListe.h
parcours.o plus_courts_chemins.o main.o: algorithmes.h GrapheMatrice.h \
	GrapheListe.h GrapheValueMatrice.h GrapheValueListe.h

clean:
	rm -f $(OBJS) graphes graphes.exe

.PHONY: clean
