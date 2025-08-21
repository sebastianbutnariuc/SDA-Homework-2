/* BUTNARIUC Sebastian-Andrei - 313CB */
#include "headers.h"

int main(int nr, char* args[]) {
    // args = ["./tema2", option, file_in, file_out]
    if (nr != 4) {
        fprintf(stderr, "EROARE ARGUMENTE\n");
        return -1;
    }

    // DESCHIDERE FISIERE
    FILE *in = NULL, *out = NULL;
    in = fopen(args[2], "rt");
    if (!in) {
        fprintf(stderr, "EROARE DESCHIDERE FISIER\n");
        return -1;
    }
    out = fopen(args[3], "wt");
    if (!out) {
        fprintf(stderr, "EROARE DESCHIDERE FISIER\n");
        fclose(in);
        return -1;
    }

    TArb a = NULL;

    // CERINTA
    switch (cerinta(args[1])) {
    case C1:
        a = cerinta_1(in);
        AfisareArb(a, out);
        break;

    case C2:
        cerinta_2(in, out);
        break;

    case C3:
        cerinta_3(in, out);
        break;

    case C4:
        cerinta_4(in, out);
        break;

    case C5:
        fprintf(out, "%d\n", cerinta_5(in));
        break;

    default:
        fprintf(stderr, "OPTIUNE INVALIDA\n");
        break;
    }

    EliberareArb(&a);
    fclose(in);
    fclose(out);
    return 0;
}
