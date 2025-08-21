/* BUTNARIUC Sebastian-Andrei - 313CB */
#include "headers.h"

/* buffer = frec + nume
    nr_cifre(frec) = nr_cifre_max(int) = 10
    space = 1
    nume = 15
    \n = 1
    \0 = 1
    total = 28
*/
#define BUFFER_SIZE 28

// in, out sunt deja deshise
TArb cerinta_1(FILE *in) {
    // Declaratii
    TArb a = NULL;
    THeap *h = NULL;
    int n = 0, frec = 0;
    char nume[MAX_NUME], enter = 0;
    char *buffer = (char*) malloc(BUFFER_SIZE * sizeof(char));

    if (!buffer) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return NULL;
    }

    // Citire date si introducere in min-heap
    fscanf(in, "%d", &n);
    if (n == 0) {
        free(buffer);
        return NULL;
    }
    fscanf(in, "%c", &enter);
    /* citesc enter pt ca dupa citesc string si imi va lua "\n"
        drept primul string */

    h = InitHeap(n, RelMinHeap);
    if (!h) {
        fprintf(stderr, "EROARE ALOCARE\n");
        free(buffer);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        fgets(buffer, BUFFER_SIZE, in);
        sscanf(buffer, "%d %s", &frec, nume);

        TSatelit *s = CreareSatelit(frec, nume);
        if (!s) {
            fprintf(stderr, "EROARE ALOCARE\n");
            free(buffer);
            EliberareHeap(&h);
            return NULL;
        }

        TArb n = CreareNod(s);
        if (!n) {
            fprintf(stderr, "EROARE ALOCARE\n");
            free(buffer);
            EliberareHeap(&h);
            EliberareSatelit(&s);
            return NULL;
        }

        InsertHeap(h, n);
    }

    // Contruire arbore pe baza min-heap + adaugare sateliti de legatura
    while (h->nrElem > 1) {
        TArb n1 = Extragere(h);
        TArb n2 = Extragere(h);

        char *conc = (char*) malloc((strlen(n1->s->nume)
            + strlen(n2->s->nume) + 2) * sizeof(char));
        if (!conc) {
            fprintf(stderr, "EROARE ALOCARE\n");
            free(buffer);
            EliberareHeap(&h);
            EliberareArb(&n1);
            EliberareArb(&n2);
            return NULL;
        }

        strcpy(conc, n1->s->nume);
        strcat(conc, n2->s->nume);

        TSatelit *s = CreareSatelit(n1->s->fr + n2->s->fr, conc);
        if (!s) {
            fprintf(stderr, "EROARE ALOCARE\n");
            free(buffer);
            EliberareHeap(&h);
            EliberareArb(&n1);
            EliberareArb(&n2);
            free(conc);
            return NULL;
        }
        free(conc);

        TArb aux = CreareNod(s);
        if (!aux) {
            fprintf(stderr, "EROARE ALOCARE\n");
            free(buffer);
            EliberareHeap(&h);
            EliberareArb(&n1);
            EliberareArb(&n2);
            free(conc);
            EliberareSatelit(&s);
            return NULL;
        }

        aux->st = n1;
        aux->dr = n2;

        InsertHeap(h, aux);
    }

    a = Extragere(h);

    free(buffer);
    EliberareHeap(&h);

    return a;
}
