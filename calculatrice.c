#include <stdio.h> // A second version I made where I removed the recursion.

void remplir(int *tab, int len) {
    for (int i = 0; i <= len; i++) {
        tab[i] = 0;
    }
}

void debug() {
    printf("debug\n");
}

int conversion(int *tab, int *len) {
    int i = *len - 1;
    int pow = 1;
    int result = 0;
    while (i != -1) {
        result += tab[i]*pow;
        tab[i] = 0;
        i--; pow*=10;
    }
    *len = 0;
    return result;
}

int lecture(char *str) {
    char *p = str;
    int profondeur = 0; // Niveau de parenthèse actuel
    int profmax = 1; // Niveau de profondeur maximum
    int taille = 0; // Taille du nombre actuellement lu
    int taillemax = 0; // Taille maximum d'un nombre

    while (*p != 0) {

        if (*p == '+' || *p == '*' || *p == '-' || *p == '/') {
            taille = 0;
            break;
        }

        switch (*p) {
            case '(' :
                profmax += (profondeur == profmax);
                profondeur++;
                break;
            case ')' :
                profondeur--;
                break;
            default :
                break;
        }

        if ((*p) >= 48 && (*p) <= 57) {
            taillemax += (taillemax == taille);
            taille++;
        }
        p++;
    }

    printf("profmax = %d, taillemax = %d\n", profmax, taillemax);

    int snbr[taillemax]; // Comme on va lire les nombres de gauche à droite, on stocke les chiffres là-dedans.
    remplir(snbr, taillemax);
    printf("snbr[0] = %d\n", snbr[0]);
    int result[profmax]; //
    result[0] = 0;
    printf("result[0] = %d, snbr[0] = %d\n", result[0], snbr[0]);
    int stockage[profmax]; //
    stockage[0] = 1;
    printf("result[0] = %d, stockage[0] = %d, snbr[0] = %d\n", result[0], stockage[0], snbr[0]);
    int operation[profmax]; //
    operation[0] = 0;
    printf("result[0] = %d, stockage[0] = %d, operation[0] = %d, snbr[0] = %d\n", result[0], stockage[0], operation[0], snbr[0]);
    p = str;

    int nombre = 0;
    int ope = 0;
    int stk = 1;

    profondeur = 0;
    taille = 0;

    while (*p != 0) {

        printf("Profondeur : %d\n", profondeur);

        if ((*p) >= 48 && (*p) <= 57) {
            snbr[taille] = (*p & 0xF);
            taille++;
        }

        if (*p == '+' || *p == '*' || *p == '-' || *p == '/') {
            ope = operation[profondeur]; // pour que ce soit plus lisible
            stk = stockage[profondeur]; // idem
            nombre = conversion(snbr, &taille);
            printf("Nombre = %d\n", nombre);


            printf("Verif 0 : stockage[%d] = %d, result[%d] = %d\n", profondeur, stockage[profondeur], profondeur, result[0]);
            result[profondeur] += ( stk * (nombre)*(ope&1) );
            stockage[profondeur] = stk*nombre*(ope == 0) + (ope == 2)*stk/nombre + ope*(ope&1);

            printf("Verif 1 : stockage[%d] = %d, result[%d] = %d\n", profondeur, stockage[profondeur], profondeur, result[0]);

            printf("%d, %d, %d, %d\n", (*p == '+'), (*p == '-'), (*p == '/'), (*p == '+') - (*p == '-') + 2*(*p == '/'));

            operation[profondeur] = (*p == '+') - (*p == '-') + 2*(*p == '/');


        }

        printf("Verif 2 : stockage[%d] = %d, result[%d] = %d\n", profondeur, stockage[profondeur], profondeur, result[0]);
        switch (*p) {
            case '(' :
                profondeur++;
                stockage[profondeur] = 1;
                operation[profondeur] = 0;
                result[profondeur] = 0;
                break;
            case ')' :
                stk = stockage[profondeur];
                ope = operation[profondeur];
                nombre = conversion(snbr, &taille);

                result[profondeur] += ( stk * (nombre)*(ope&1) );
                stockage[profondeur] = stk*nombre*(ope == 0) + (ope == 2)*stk/nombre + ope*(ope&1);

                snbr[0] = result[profondeur] + stockage[profondeur];
                taille = 1; // Après une parenthèse fermée, il y a normalement un opérateur ou une autre parenthèse fermée.
                // On stocke le résultat de la parenthèse ici, et on change "taille" à 1, pour qu'il soit mis sur "nombre" ensuite.

                profondeur--;
                break;
            default :
                break;
        }
        printf("Verif 3 : stockage[%d] = %d, result[%d] = %d\n", profondeur, stockage[profondeur], profondeur, result[0]);
        p++;
    }



    nombre = conversion(snbr, &taille);
    printf("Nombre : %d\n", nombre);
    stk = stockage[0];
    ope = operation[0];

    printf("result[0] = %d, stockage[0] = %d\n", result[0], stockage[0]);
    result[0] += (stk * (nombre)*(ope&1));
    stockage[0] = stk*nombre*(ope == 0) + (ope == 2)*stk/nombre + ope*(ope&1);
    printf("result[0] = %d, stockage[0] = %d\n", result[0], stockage[0]);
    result[0] += stockage[0];

    return result[0];
}

int main(void) {


    printf("%d\n", lecture("3 + 2"));
    return 0;

    printf("%d\n", lecture("3 - 2"));
    printf("%d\n", lecture("3 + 6"));
    printf("%d\n", lecture("(3 + 2) * (3 - 2)"));
    printf("%d\n\n", lecture("(3 / 2) * (3 - 2)"));

    printf("%d\n", lecture("( (7 * (64 + 17) ) + (5 + (17 * 2) ) ) * 2"));
    printf("%d\n", ( (7 * (64 + 17) ) + (5 + (17 * 2) ) ) * 2);

    printf("%d\n", lecture("( (7 * (64 / 17) ) / (5 + (17 / 2) ) ) * 2"));
    printf("%d\n", ( (7 * (64 / 17) ) / (5 + (17 / 2) ) ) * 2);

    printf("%d\n", lecture("( (7 * (64 / 17) ) / (5 - (17 / 2) ) ) * 2"));
    printf("%d\n\n", ( (7 * (64 / 17) ) / (5 - (17 / 2) ) ) * 2);

    printf("%d\n", lecture("-3*9 + 18"));
    printf("%d\n", lecture("-(-3)"));
    printf("%d\n", lecture("-(-3)  t dfsofghsdflopgh"));
    printf("%d\n", lecture("(Bon (jour! 7je *vie (ns6 mettre 4  l/e 1 bazar7) )p a r/r r (5tt  -t o u(1t 7 / 2)!!  ) ) * 2!!"));

    return 0;
}
