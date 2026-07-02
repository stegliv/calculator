#include <stdio.h> // This version uses reucrsion

void remplir(int *tab, int len) {
    for (int i = 0; i <= len; i++) {
        tab[i] = 0;
    }
}

int lecture(char *str) {
    int parentheses = 1;
    int protection = 1;
    int additions = 0; // C'est le nombre d'opérateurs, nom à changer.
    char *p = str;
    int len = 0;
    while (parentheses != 0) {
        switch (*p) {
            case '+' : additions = additions + (parentheses&1); break;
            case '*' : additions = additions + (parentheses&1); break;
            case '-' : additions = additions + (parentheses&1); break;
            case '/' : additions = additions + (parentheses&1); break;
            case '(' : parentheses = parentheses<<1; break;
            case ')' : parentheses = parentheses>>1; break; // Position de la dernière parenthèse.
            case 0 : parentheses = 0; break; // Dans le cas où on arrive à la fin de la chaîne de caractères
            default : break;
        }
        p++;
        len++;
    }
    len-=2;
    int total = 2*(additions) + 1;
    int nombres[total]; remplir(nombres, total); // Ici on crée un tableau, où on va stocker les nombres et les opérateurs.
    // C'est le nombre d'opérateurs qui nous donne sur combien d'éléments nous devons opérer, et dans le cas où nous
    // entrons dans une parenthèse, on arrête de compter jusqu'à ce qu'on en sort. Par exemple, ( . + . ) * ., c'est
    // deux éléments. La fonction fera plus tard un appel récursif pour calculer ce qu'il y a dans la parenthèse.

    int i = (total - 1);
    int puissance = 1;
    parentheses = 1;
    while (len != -1) {
        if (str[len] >= 48 && str[len] <= 57) {
            nombres[i] += (str[len] & 0b1111) * puissance;
            puissance *= 10;
        } // On lit de droite à gauche pour faciliter la lecture des nombres. Si un nombre commence par 3 en partant
        // de la droite, on sait directement que c'est le chiffre des unités. Si ensuite on a 2, on y ajoutera deux
        // dizaines. Et ainsi de suite.
        // Si en revanche un nombre commence par 5 en partant de la gauche, on ne sait pas si ce chiffre est celui de l'unité,
        // des milliers, ou même des centaines de quadrilliards.

        int condition = (parentheses)&1; // Ceci va nous servir à ne pas avoir à calculer plusieurs fois (parentheses == 0).
        switch (str[len]) {
            case '*' :
                i -= 2*condition;
                puissance = 1;
                break;
            case '/' :
                i -= condition;
                puissance = 1;
                nombres[i] += 2*condition;
                i -= condition;
                break;
            case '+' :
                i -= condition;
                puissance = 1;
                nombres[i] += condition;
                i -= condition;
                break;
            case '-' :
                i -= condition;
                puissance = 1;
                nombres[i] -= condition;
                i -= condition;
                break;
            case ')' : parentheses = parentheses<<1; break;
            case '(' :
                parentheses = parentheses>>1;
                if (parentheses == 1) {
                    nombres[i] = lecture(str + len + 1); // Lorsqu'on arrive ici, on est forcément dans une parenthèse,
                    // on commence la lecture un cran après pour ne pas commencer par la parenthèse où on se trouve.
                    // La première partie de la fonction lecture va détecter elle-même jusqu'où il faut lire la
                    // chaîne de caractères.
                }
                break; // L'idée ici est de relancer la fonction seulement dans le cas où on est sorti d'un bloc de parenthèses,
                // pour compléter la case laissée vide. La première partie de la fonction lecture va nous permettre de savoir
                // quelle partie de l'expression calculer.
            default :
                break;
        }
        len--;
    }

    total--;
    int m = 2;
    int stockage = nombres[0];
    int result = 0;
    int ope;
    int nbr;
    int div;
    int mult;
    while (m != total + 2) {
        ope = nombres[m - 1];
        nbr = nombres[m];

        div = ((ope & 2)>>1) & ((~ope) & 1); // Vaut 1 seulement quand ope vaut 2.
        mult = ( ((~ope)&2)>>1 ) & ((~ope)&1); // Vaut 1 si et seulement si ope vaut 0.

        // ope peut valoir +- 1, 0 ou 0b10. ope&1 trie entre les additions/soustractions (1) et les multiplications/divisions (0).

        protection = protection>>((div)&(nbr == 0)); // On détecte ici les divisions par 0.
        // Note : ne sert à rien pour l'instant. Cette ligne est là pour renvoyer un message d'erreur si l'expression
        // contient une division par 0. Je n'ai pas encore implémenté cette fonctionnalité.

        result +=  stockage * (ope & 1);
        stockage   =    stockage * mult * nbr     +      div * stockage / (nbr + (nbr == 0))      +     nbr*(ope & 1)*ope;
        // Quand mult vaut 1, div et (ope&1) valent 0, on regarde le premier terme de la somme.
            // On multiplie ce qui est contenu dans stockage par le nombre lu actuellement, nbr.
        // Quand div vaut 1, mult et (ope&1) valent 0, on regarde alors le deuxième terme.
            // Ici on va simplement diviser stockage par nbr.
        // Même histoire pour (ope&1), sauf qu'ici on couvre à la fois les additions et les soustractions.
            // Ici on remet la valeur de stockage sur le nombre actuel, pour calculer un nouveau produit.
            // On multiplie aussi par ope, pour avoir un nombre négatif lorsqu'on a une soustraction.
        m += 2;
    }
    result += stockage;
    return result;
}

int main() {

    printf("%d\n", lecture("3 + 2"));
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

// Notes : Le système de protection contre les expressions avec une mauvaise syntaxe ou les divisions par zéro n'est pas
// complètement implémenté ici. En principe, en mettant des caractères inconnus par le système, ceux-ci ne seront juste pas
// lus. Par ailleurs, écrire "-3" semble fonctionner, bien qu'à la base le programme n'étais pas censé prendre en charge
// ce type d'expression directement. Pour les divisions par 0, le programme fera une division par 1 à la place. Je compte
// ajouter un code d'erreur à la place.
