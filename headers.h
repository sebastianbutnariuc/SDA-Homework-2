/* BUTNARIUC Sebastian-Andrei - 313CB */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* CONSTANTS */
#define MAX_NUME 16
#define C1 1
#define C2 2
#define C3 3
#define C4 4
#define C5 5
#define SIZE_OF_CODIF 1002  // size 1000 + '\n' + '\0'

/* STRUCTS -- TYPEDEFS */

typedef struct {
    char *nume;
    int fr;
} TSatelit;

typedef struct nod {
    TSatelit *s;
    struct nod *st, *dr;
} TNod, *TArb;

typedef int (*TFCmp)(TArb, TArb);

typedef struct {
    int nrMax, nrElem;
    TArb *v;
    TFCmp comp;
} THeap;

typedef struct cel {
    TArb info;
    struct cel *urm;
} TCelula, *TLista;

typedef struct {
    TLista inc, sf;
} TCoada;

/* FUNCTION HEADERS */

int cerinta(char *option);

// Heap
int RelMinHeap(TArb a, TArb b);   // functia de comparare pt min-heap
THeap* InitHeap(int nrMax, TFCmp comp);  // alocare heap
void InsertHeap(THeap *h, TArb s);
TArb Extragere(THeap *h);
void EliberareHeap(THeap **h);

// Arbore
void EliberareArb(TArb *a);
TArb CreareNod(TSatelit *s);
void AfisareArb(TArb a, FILE *out);
TArb CautaSatelit(TArb a, char *nume);

// Satelit
TSatelit* CreareSatelit(int frecventa, char *nume);
void EliberareSatelit(TSatelit **s);

// Coada
TCoada* InitQ(void);
TArb ExtrQ(TCoada *c);
int InsertQ(TCoada *c, TArb a);
void EliberareQ(TCoada **c);

// Cerinte
TArb cerinta_1(FILE *in);
void cerinta_2(FILE *in, FILE *out);
void cerinta_3(FILE *in, FILE *out);
void cerinta_4(FILE *in, FILE *out);
int cerinta_5(FILE *in);
