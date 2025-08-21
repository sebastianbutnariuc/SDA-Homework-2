/* BUTNARIUC Sebastian-Andrei - 313CB */
#include "headers.h"

/* Functie cerinta */

int cerinta(char *option) {
    if (!strcmp(option, "-c1")) {
        return C1;
    }
    if (!strcmp(option, "-c2")) {
        return C2;
    }
    if (!strcmp(option, "-c3")) {
        return C3;
    }
    if (!strcmp(option, "-c4")) {
        return C4;
    }
    if (!strcmp(option, "-c5")) {
        return C5;
    }
    return 0;
}

/* Functii heap */

int RelMinHeap(TArb a, TArb b) {
    if (a->s->fr != b->s->fr) {
        return a->s->fr < b->s->fr;   // compar frecventa
    } else if (strcmp(a->s->nume, b->s->nume) < 0) {  // compar numele
        return 1;
    } else {
        return 0;
    }
}

THeap* InitHeap(int nrMax, TFCmp comp) {
    THeap *h = (THeap*) malloc(sizeof(THeap));
    if (!h) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return NULL;
    }

    h->v = (TArb*) malloc(nrMax * sizeof(TArb));
    if (!h->v) {
        fprintf(stderr, "EROARE ALOCARE\n");
        free(h);
        return NULL;
    }

    h->nrMax = nrMax;
    h->nrElem = 0;
    h->comp = comp;

    return h;
}

void InsertHeap(THeap *h, TArb s) {
    if (s == NULL) {
        return;
    }
    // Declarari
    int i = 0;

    // Realocam daca este cazul
    if (h->nrElem == h->nrMax) {
        h->nrMax++;
        h->v = (TArb*) realloc(h->v, h->nrMax * sizeof(TArb));
        if (!h->v) {
            fprintf(stderr, "EROARE ALOCARE\n");
            return;
        }
    }

    h->v[h->nrElem++] = s;
    i = h->nrElem - 1;
    while (i > 0) {
        if (h->comp(h->v[i], h->v[(i - 1) / 2])) {
            // Swap intre parite si fiu
            TArb aux = h->v[i];
            h->v[i] = h->v[(i - 1) / 2];
            h->v[(i - 1) / 2] = aux;
            i = (i - 1) / 2;
        } else {
            break;
        }
    }
}

TArb Extragere(THeap *h) {
    // Declarari
    int i = 0;
    TArb cmp = 0;

    // Se extrage primul element; se face de la final // swap
    TArb ret = h->v[0];
    h->v[0] = h->v[h->nrElem - 1];


    h->nrElem--;
    // Realocare memorie
    h->nrMax--;
    h->v = (TArb*) realloc(h->v, (h->nrElem) * sizeof(TArb));

    while (i < h->nrElem) {
        if (i * 2 + 1 < h->nrElem) {
            if (i * 2 + 2 < h->nrElem) {
                if (h->comp(h->v[2 * i + 1], h->v[2 * i + 2])) {
                    cmp = h->v[2 * i + 1];
                    i = 2 * i + 1;
                } else {
                    cmp = h->v[2 * i + 2];
                    i = 2 * i + 2;
                }
            } else {
                cmp = h->v[2 * i + 1];
                i = 2 * i + 1;
            }
        } else {
            break;
        }

        // Acum i e copilul
        if (h->comp(h->v[(i - 1) / 2], cmp) == 0) {
            TArb aux = h->v[i];
            h->v[i] = h->v[(i - 1) / 2];
            h->v[(i - 1) / 2] = aux;
        } else {
            break;
        }
    }

    return ret;
}

void EliberareHeap(THeap **h) {
    for (int i = 0; i < (*h)->nrElem; i++) {
        EliberareArb(&((*h)->v[i]));
    }
    free((*h)->v);
    free(*h);
}

/* Functie alocare satelit (ca informatie) */

TSatelit* CreareSatelit(int frecventa, char *nume) {
    TSatelit *s = (TSatelit*) malloc(sizeof(TSatelit));
    if (!s) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return NULL;
    }

    s->fr = frecventa;
    s->nume = strdup(nume);
    if (!s->nume) {
        fprintf(stderr, "EROARE ALOCARE\n");
        free(s);
        return NULL;
    }

    return s;
}

void EliberareSatelit(TSatelit **s) {
    free((*s)->nume);
    free(*s);
}

/* Functii coada */

TCoada* InitQ(void) {
    TCoada *c = (TCoada*) malloc(sizeof(TCoada));
     if (!c) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return NULL;
    }

    c->inc = NULL;
    c->sf = NULL;
    return c;
}

/* Se extrage de la inceput */
TArb ExtrQ(TCoada *c) {
    if (c->inc == NULL) {
        return NULL;
    }

    TLista aux = c->inc;
    TArb ret = aux->info;

    if (c->inc != c->sf) {
        c->inc = c->inc->urm;
    } else {
        c->inc = NULL;
        c->sf = NULL;
    }
    free(aux);

    return ret;
}

/* intoarce 1: operatie reusita, 0: in caz contrar */
/* adauga elementul x la sfarsitul cozii */
int InsertQ(TCoada *c, TArb a) {
    TLista new = NULL;
    // Aloc celula
    new = malloc(sizeof(TCelula));
    if (!new) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return 0;
    }
    new->info = a;
    new->urm = NULL;

    if (c->inc == NULL) {
        c->inc = new;
        c->sf = new;
    } else {
        c->sf->urm = new;
        c->sf = new;
    }

    return 1;
}

void EliberareQ(TCoada **c) {
    if (!(*c)) {
        return;
    }
    if (!(*c)->inc) {
        free(*c);
        return;
    }

    while ((*c)->inc != (*c)->sf) {
        TLista aux = (*c)->inc;
        (*c)->inc = (*c)->inc->urm;
        free(aux);
    }
    free((*c)->inc);
    free(*c);
}

/* Functii arbore */

TArb CreareNod(TSatelit *s) {
    TArb a = (TArb) malloc(sizeof(TNod));
    if (!a) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return NULL;
    }

    a->s = s;
    a->st = NULL;
    a->dr = NULL;

    return a;
}

void AfisareArb(TArb a, FILE *out) {
    if (!a) {
        return;
    }

    TCoada *c = InitQ();
    if (!c) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return;
    }

    InsertQ(c, a);
    InsertQ(c, NULL);   // marchez sfarsitul nivelului

    while (c->inc) {
        TArb n = ExtrQ(c);

        if (n == NULL) {
            fseek(out, -1, SEEK_CUR);   // elimin spatiu
            fprintf(out, "\n");  // trecem la nivelul urmator
            if (c->inc) {
                InsertQ(c, NULL);   // marchez nivelul
            }
        } else {
            fprintf(out, "%d-%s ", n->s->fr, n->s->nume);
            if (n->st) {
                InsertQ(c, n->st);
            }
            if (n->dr) {
                InsertQ(c, n->dr);
            }
        }
    }
    EliberareQ(&c);
}

void EliberareArb(TArb *a) {
    if (!(*a)) {
        return;
    }

    EliberareArb(&(*a)->st);
    EliberareArb(&(*a)->dr);
    EliberareSatelit(&((*a)->s));

    free(*a);
}
