/* BUTNARIUC Sebastian-Andrei - 313CB */
#include "headers.h"

TArb CautaSatelit(TArb a, char *nume) {
    if (!a) {
        return NULL;
    }

    if (!strcmp(a->s->nume, nume)) {
        return a;
    }
    TArb st = CautaSatelit(a->st, nume);
    TArb dr = CautaSatelit(a->dr, nume);

    if (st) {
        return st;
    }
    return dr;
}

TArb CautaParinte(TArb a, TArb n1, TArb n2) {
    if (!a || a == n1 || a == n2) {
        return a;   // daca unul din noduri e
            // radacina (adica am gasit parinte) sau daca e null
    }

    TArb st = CautaParinte(a->st, n1, n2);
    TArb dr = CautaParinte(a->dr, n1, n2);

    // daca ambele au returnat nenul, inseamna ca sunt fii pe ambele cai,
    // deci e parinte. intrucat parcurg in adancime, e cel mai mic stramos comun
    if (st && dr) {
        return a;
    }

    if (st) {
        return st;
    }
    return dr;
}

void cerinta_4(FILE *in, FILE *out) {
    TArb a = cerinta_1(in);
    if (!a) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return;
    }

    int n = 0;
    char enter = 0, *line = NULL;

    fscanf(in, "%d", &n);
    fscanf(in, "%c", &enter);   // citesc enter

    line = (char*) malloc(SIZE_OF_CODIF * sizeof(char));
    if (!line) {
        fprintf(stderr, "EROARE ALOCARE\n");
        EliberareArb(&a);
        return;
    }

    TCoada *q = InitQ();
    if (!q) {
        fprintf(stderr, "EROARE ALOCARE\n");
        EliberareArb(&a);
        free(line);
        return;
    }
    for (int i = 0; i < n; i++) {
        fgets(line, SIZE_OF_CODIF - 1, in);  // citeste 1000 + '\n'
        line[strlen(line) - 1] = '\0';  // elimin \\n'

        // caut satelitul in arbore si creez o noua coada cu satelitii doriti
        InsertQ(q, CautaSatelit(a, line));
    }

    TLista p = q->inc;
    TArb ret = p->info;
    p = p->urm;

    // cautam peintele a cate doua noduri pana la final
    while (p != NULL) {
        ret = CautaParinte(a, ret, p->info);
        p = p->urm;
    }

    fprintf(out, "%s\n", ret->s->nume);

    free(line);
    EliberareArb(&a);
    EliberareQ(&q);
}
