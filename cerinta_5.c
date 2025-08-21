/* BUTNARIUC Sebastian-Andrei - 313CB */
#include "headers.h"

/* Arborele multicai */

typedef struct nod_arb_mul {
    TSatelit *info;
    struct nod_arb_mul *left;  /* left son */
    struct nod_arb_mul *right;  /* right sibling */
} Node, *Tree;

/* Functii arbore multicai */

Tree createNode(TSatelit *data) {
    Tree newnode = malloc(sizeof(Node));
    if (!newnode) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return NULL;
    }
    newnode->info = data;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

void addChild(Tree parent, Tree child) {
    if (parent->left == NULL)  {
        parent->left = child;
    } else {
        Tree current = parent->left;
        while (current->right) {
            current = current->right;
        }
        current->right = child;
    }
}

Tree findNode(Tree root, char *name) {
    if (!root) {
        return NULL;
    }

    if (!strcmp(root->info->nume, name)) {
        return root;
    }

    Tree sibling = findNode(root->right, name);
    Tree son = findNode(root->left, name);

    if (sibling) {
        return sibling;
    }
    return son;
}

void freeTree(Tree *root) {
    if (!root) {
        return;
    }
    if (!(*root)) {
        return;
    }

    // eliberez recuriv copiii
    freeTree(&((*root)->left));

    // eliberez recursiv fratii
    freeTree(&((*root)->right));

    // eliberez radacina
    EliberareSatelit(&((*root)->info));
    free(*root);
}

/* Lista de arbori */

typedef struct celula_lista_arbori_multicai {
    TArb origin;
    Tree root;
    struct celula_lista_arbori_multicai *next;
} TAC, *TAL;

/* Functii lista */

void freeListPlusTree(TAL *aL) {
    if (!(*aL)) {
        return;
    }

    TAL ant = NULL;

    while (*aL) {
        ant = *aL;
        *aL = (*aL)->next;
        freeTree(&(ant->root));
        free(ant);
    }
}

/* Alte functii */

// Caluclez LCA - poate fi in arborele original sau in arborele multicai
// Deci am doua cazuri

// ret -1 daca nu a gasit // nivelul altfel
int level_in_original(TArb root, char *name) {
    if (!root) {
        return -1;
    }
    if (!strcmp(root->s->nume, name)) {
        return 0;
    }

    int left = level_in_original(root->st, name);
    if (left != -1) {
        return 1 + left;
    }

    int right = level_in_original(root->dr, name);
    if (right != -1) {
        return 1 + right;
    }

    return -1;  // not found
}

// ret -1 daca nu a gasit // nivelul altfel
int level_in_multi(Tree root, char *name) {
    if (!root) {
        return -1;
    }
    if (!strcmp(root->info->nume, name)) {
        return 0;
    }

    // copii
    int child = level_in_multi(root->left, name);
    if (child != -1) {
        return 1 + child;
    }

    // frati
    int sibling = level_in_multi(root->right, name);
    if (sibling != -1) {
        return sibling;
    }

    return -1;
}

TAL lookForNode(TAL list, char *name) {
    while (list) {
        Tree found = findNode(list->root, name);
        if (found) {
            return list;    // am gasit in acest tree
        }
        list = list->next;
    }
    return NULL;    // nu am gasit
}

TArb getLCAbinar(TArb root, char *node1, char *node2) {
    if (!root) {
        return NULL;
    }

    if (!strcmp(root->s->nume, node1) || !strcmp(root->s->nume, node2)) {
        return root;
    }

    TArb leftLCA = getLCAbinar(root->st, node1, node2);
    TArb rightLCA = getLCAbinar(root->dr, node1, node2);

    if (leftLCA && rightLCA) {
        return root;    // daca e si pt st si dr e parintele comun
    }

    if (leftLCA) {
        return leftLCA;
    }
    return rightLCA;
}

Tree getLCAmulti(Tree root, char *node1, char *node2) {
    if (!root) {
        return NULL;
    }

    if (!strcmp(root->info->nume, node1) || !strcmp(root->info->nume, node2)) {
        return root;
    }

    // copii
    Tree child = root->left;
    Tree foundInChildren = NULL;
    int count = 0;  // nr de copii

    while (child) {
        Tree res = getLCAmulti(child, node1, node2);
        if (res) {
            count++;
            if (!foundInChildren) {
                foundInChildren = res;
            }
        }
        child = child->right;  // urmatorul frate
    }

    // daca sunt 2 copii insemana ca root e parintele comun
    if (count > 1) {
        return root;
    }

    // cautam in copilul in care am gasit
    if (count == 1) {
        return foundInChildren;
    }

    // daca nu am gasit
    return NULL;
}

void getLCA(TArb a, TAL list, char *nume1, char *nume2,
            TArb *outBinar, Tree *outMulti) {
    *outBinar = NULL;   // ret radacina din arb original
    *outMulti = NULL;   // ret radacina din arb multicai
    // nu stim unde se afla radacina comuna

    TArb node1 = CautaSatelit(a, nume1);
    TArb node2 = CautaSatelit(a, nume2);

    // daca se afla in arbore original
    if (node1 && node2) {
        *outBinar = getLCAbinar(a, nume1, nume2);
        return;
    }

    // daca primul e in original si al doilea in multicai
    if (node1 && !node2) {
        TAL where = lookForNode(list, nume2);
        *outBinar = getLCAbinar(a, nume1, where->origin->s->nume);
        return;
    }

    // daca primul e in multicai si al doilea in roiginal
    if (!node1 && node2) {
        TAL where = lookForNode(list, nume1);
        *outBinar = getLCAbinar(a, nume2, where->origin->s->nume);
        return;
    }

    // daca amandoua sunt in arbori multicai

    TAL where1 = lookForNode(list, nume1);
    TAL where2 = lookForNode(list, nume2);

    if (where1 == where2) {  // daca se afla in aceasi arbore multicai
        *outMulti = getLCAmulti(where1->root, nume1, nume2);
    } else {    // altfel radacina e in arbore original
        *outBinar = getLCAbinar(a,
            where1->origin->s->nume, where2->origin->s->nume);
    }
}

int cerinta_5(FILE *in) {
    TArb a = cerinta_1(in);
    if (!a) {
        fprintf(stderr, "EROARE ALOCARE\n");
        return -1;
    }

    /* Pseudocod
        1. Creez o lista de arbori multicai, cu doua info [rad; nod din arbore initial de cale e legat]
        2. distanta(N1, N2) = Lev(N1) + Lev(N2), unde
            Lev(N) = nivelul nodului, considerand radacina, Lowest Common Ancestor de N1 si N2
            Lev(N) = nivelul(N) :: daca N apratine arbore initial // 1 + nivelTREE_multicai(N) :: daca
                N se afla in arbore multicai
        ,,, Nu stiu daca Lowest Common Ancestor merge si daca unul dintre noduri e tatal celuilalt
        ,,, Exemplul cu nodurile albastre din enunt
    */


    char *buffer = (char*) malloc(SIZE_OF_CODIF * sizeof(char));
    if (!buffer) {
        fprintf(stderr, "EROARE ALOCARE\n");
        EliberareArb(&a);
        return -1;
    }

    int n = 0;  // numar arbori multicai

    fscanf(in, "%d", &n);

    TAL list = NULL;

    // citesc enter
    char enter = 0;
    fscanf(in, "%c", &enter);

    for (int i = 0; i < n; i++) {
        // pentru fiecare arbore multicai
        // TArb de care se leaga
        fgets(buffer, SIZE_OF_CODIF - 1, in);
        buffer[strlen(buffer) - 1] = '\0';
        TArb org = CautaSatelit(a, buffer);
        // presupun ca se gasesc toti satelitii

        // primul nod din TREE
        int frec = 0;
        char *name = (char*) malloc(MAX_NUME * sizeof(char));
        if (!name) {
            fprintf(stderr, "EROARE ALOCARE\n");
            EliberareArb(&a);
            free(buffer);
            return -1;
        }
        fgets(buffer, SIZE_OF_CODIF - 1, in);
        sscanf(buffer, "%d %s", &frec, name);
        TSatelit *s = CreareSatelit(frec, name);
        if (!s) {
            fprintf(stderr, "EROARE ALOCARE\n");
            EliberareArb(&a);
            free(buffer);
            free(name);
            return -1;
        }
        Tree t = createNode(s);
        if (!t) {
            fprintf(stderr, "EROARE ALOCARE\n");
            EliberareArb(&a);
            free(buffer);
            free(name);
            EliberareSatelit(&s);
            return -1;
        }

        // creez TREE
        int nrParents = 0;
        fgets(buffer, SIZE_OF_CODIF - 1, in);
        sscanf(buffer, "%d", &nrParents);
        for (int j = 0; j < nrParents; j++) {
            // parintele
            fgets(buffer, SIZE_OF_CODIF - 1, in);
            buffer[strlen(buffer) - 1] = '\0';

            Tree parent = findNode(t, buffer);
            // presupun ca se gaseste

            // adaug copii
            int nrKids = 0;
            fgets(buffer, SIZE_OF_CODIF - 1, in);
            sscanf(buffer, "%d", &nrKids);

            for (int k = 0; k < nrKids; k++) {
                fgets(buffer, SIZE_OF_CODIF - 1, in);
                sscanf(buffer, "%d %s", &frec, name);
                s = CreareSatelit(frec, name);
                if (!s) {
                    fprintf(stderr, "EROARE ALOCARE\n");
                    EliberareArb(&a);
                    free(buffer);
                    free(name);
                    freeTree(&t);
                    EliberareSatelit(&s);
                    return -1;
                }
                addChild(parent, createNode(s));
            }
        }
        free(name);

        // adaugare in lista
        if (!list) {
            list = (TAL) malloc(sizeof(TAC));
            if (!list) {
                fprintf(stderr, "EROARE ALOCARE\n");
                EliberareArb(&a);
                free(buffer);
                freeTree(&t);
                return -1;
            }

            list->next = NULL;
            list->origin = org;
            list->root = t;
        } else {
            TAL aux = (TAL) malloc(sizeof(TAC));
            if (!aux) {
                fprintf(stderr, "EROARE ALOCARE\n");
                EliberareArb(&a);
                free(buffer);
                freeListPlusTree(&list);
                return -1;
            }

            aux->next = list;
            aux->origin = org;
            aux->root = t;
            list = aux;
        }
    }

    // calculez distanta
    int dist = 0, lev1 = 0, lev2 = 0;

    char *node1 = (char*) malloc(SIZE_OF_CODIF * sizeof(char));
    if (!node1) {
        fprintf(stderr, "EROARE ALOCARE\n");
        EliberareArb(&a);
        free(buffer);
        freeListPlusTree(&list);
        return -1;
    }
    char *node2 = (char*) malloc(SIZE_OF_CODIF * sizeof(char));
    if (!node1) {
        fprintf(stderr, "EROARE ALOCARE\n");
        EliberareArb(&a);
        free(buffer);
        free(node1);
        freeListPlusTree(&list);
        return -1;
    }
    fgets(buffer, SIZE_OF_CODIF - 1, in);
    sscanf(buffer, "%s %s", node1, node2);


    // cazuri
    TArb verif1 = CautaSatelit(a, node1);
    TArb verif2 = CautaSatelit(a, node2);

    TArb rad = NULL;
    Tree rad_ = NULL;

    getLCA(a, list, node1, node2, &rad, &rad_);
    if (!rad) {  // daca se afla in acelasi Tree
        TAL where = lookForNode(list, node1);
        lev1 = level_in_multi(where->root, node1);
        lev2 = level_in_multi(where->root, node2);
    } else {
        if (verif1) {
            lev1 = level_in_original(rad, node1);
        } else {
            // returneaza elem din lista de
            // tree-uri multicai (pentru a sti origin)
            TAL where = lookForNode(list, node1);

            lev1 = level_in_multi(where->root, node1) +
                level_in_original(rad, where->origin->s->nume) + 1;
        }
        if (verif2) {
            lev2 = level_in_original(rad, node2);
        } else {
            // returneaza elem din lista de
            // tree-uri multicai (pentru a sti origin)
            TAL where = lookForNode(list, node2);

            lev2 = level_in_multi(where->root, node2) +
                level_in_original(rad, where->origin->s->nume) + 1;
        }
    }

    dist = lev1 + lev2;

    free(node1);
    free(node2);
    free(buffer);
    freeListPlusTree(&list);
    EliberareArb(&a);
    return dist;
}
