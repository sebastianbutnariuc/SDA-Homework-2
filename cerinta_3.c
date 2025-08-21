/* BUTNARIUC Sebastian-Andrei - 313CB */
#include "headers.h"

int Frunza(TArb a) {
    if (a->st == NULL) {
        if (a->dr == NULL) {
            return 1;
        }
    }
    return 0;
}

void cerinta_3(FILE *in, FILE *out) {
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

    for (int i = 0; i < n; i++) {
        fgets(line, SIZE_OF_CODIF - 1, in);  // citeste 1000 + '\n'
        line[strlen(line) - 1] = '\0';  // elimin \\n'

        // vad daca ma duc in stanga sau in dreapta
        TArb r = a;
        while (!Frunza(r)) {
            int ok = 0;
            char *p = NULL;
            // caut string (cu precizie) in stanga
            p = strstr(r->st->s->nume, line);
            while (!ok && p) {
                if (p[strlen(line)] >= '0' && p[strlen(line)] <= '9') {
                    // daca e cifra, nu e string-ul cautat
                    p = strstr(p + strlen(line), line);  // mai cautam
                } else {
                    ok = 1;
                }
            }
            // cautam in dreapta
            p = strstr(r->dr->s->nume, line);
            while (!ok && p) {
                if (p[strlen(line)] >= '0' && p[strlen(line)] <= '9') {
                    // daca e cifra, nu e string-ul cautat
                    p = strstr(p + strlen(line), line);  // mai cautam
                } else {
                    ok = 2;
                }
            }
            if (ok == 1) {
                fprintf(out, "0");
                r = r->st;
            } else {
                fprintf(out, "1");
                r = r->dr;
            }
        }
    }

    free(line);
    EliberareArb(&a);
}
