/* BUTNARIUC Sebastian-Andrei - 313CB */
#include "headers.h"

void cerinta_2(FILE *in, FILE *out) {
    TArb a = cerinta_1(in);
    if (!a) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return;
    }

    int n = 0;
    char enter = 0, *line = NULL;

    line = (char*) malloc(SIZE_OF_CODIF * sizeof(char));
    if (!line) {
        fprintf(stderr, "EROARE ALOCARE\n");
        EliberareArb(&a);
        return;
    }

    fscanf(in, "%d", &n);
    fscanf(in, "%c", &enter);   // citesc enter

    for (int i = 0; i < n; i++) {
        fgets(line, SIZE_OF_CODIF - 1, in);  // citeste 1000 + '\n'
        line[strlen(line) - 1] = '\0';  // elimin \\n'

        int k = 0;
        TArb r = a;
        while (line[k] != '\0') {
            if (line[k] == '0') {
                r = r->st;
                if (r->st == NULL && r->dr == NULL) {
                    fprintf(out, "%s ", r->s->nume);
                    r = a;
                }
            } else {
                r = r->dr;
                if (r->st == NULL && r->dr == NULL) {
                    fprintf(out, "%s ", r->s->nume);
                    r = a;
                }
            }
            k++;
        }

        fseek(out, -1, SEEK_CUR);
        fprintf(out, "\n");
    }

    free(line);
    EliberareArb(&a);
}
