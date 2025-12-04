#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ID_LEN 50
#define MAX_SYMBOLS 100

/* ------------------------------------------------------------
   Types pour les types (sémantique) et codes de tokens
   ------------------------------------------------------------ */
typedef enum {           //on a définit les différents types possibles des expressions de notre language
    TYPE_NONE = 0,
    TYPE_INTEGER,
    TYPE_CHAR
} DataType;

typedef enum {                   //Cet enum représente tous les tokens (unités lexicales) reconnus par l'analyseur lexical du compilateur.
    EOF_TOKEN = 0,
    PROGRAM, VAR, INTEGER, CHAR, BEGIN_, END_,
    IF_, THEN, ELSE_, WHILE_, DO_,
    READ, READLN, WRITE, WRITELN,
    ID, NB,
    PTVIRG, DEUXPTS, VIRG, POINT, PARO, PARF,
    AFFECT,
    EGAL, DIFF, INF, INFEG, SUP, SUPEG,
    PLUS, MOINS, OU,
    MUL, DIV, MOD, ET
} TokenCode;
//______________________________________________________________________________________________________________________________//

//TABLE DES SYMBOLES:

// cette structure enregistre les informations sur chaque identificateur: son nom, son type de donnée et s'il a été déclaré ou non.
typedef struct {
    char name[MAX_ID_LEN];
    DataType type;
    int declared; /* 1 si déclarée, 0 sinon */
} Symbol;

// tableau statique pour la table des symboles:
Symbol table[MAX_SYMBOLS];
// Compteur du nombre d'identificateurs actuellement dans la table des symboles:
int nb_id = 0;

/* Ajoute un identificateur à la table si absent, retourne index */
int insert_symbol(const char *name) {
    //verif si identificateur existe deja?
    for (int i = 0; i < nb_id; i++) {
        if (strcmp(table[i].name, name) == 0) return i;
    }
    //verif s'il y a de la place dans la table:
    if (nb_id >= MAX_SYMBOLS) {
        fprintf(stderr, "Erreur : table des symboles pleine.\n");
        exit(1);
    }
    //copier le nom et initialiser les autres champs:
    strncpy(table[nb_id].name, name, MAX_ID_LEN-1);
    //s'assurer que la chaîne est terminée par un caractère nul
    table[nb_id].name[MAX_ID_LEN-1] = '\0';
    table[nb_id].type = TYPE_NONE;
    table[nb_id].declared = 0;
    return nb_id++;
}

/* Cherche un symbole, retourne indice si trouvé, -1 si non trouvé */
int lookup_symbol(const char *name) {
    for (int i = 0; i < nb_id; i++)
        if (strcmp(table[i].name, name) == 0)
            return i;
    return -1;
}
//______________________________________________________________________________________________________________________________//


/* ------------------------------------------------------------
   Fonctions d'erreurs sémantiques et vérifications
   ------------------------------------------------------------ */
void erreur_semantique(const char *msg) {
    printf("\nERREUR SEMANTIQUE: %s\n", msg);
    exit(1);
}

void verifier_declared(const char *id) {
    int idx = lookup_symbol(id);
    if (idx < 0 || table[idx].declared == 0)
        erreur_semantique("Utilisation d'un identificateur non declare.");
}

//______________________________________________________________________________________________________________________________//

/* ------------------------------------------------------------
   Analyseur lexical (lecture depuis stdin):
   - remplit `lexeme` et `num_value`
   - renvoie un TokenCode
   ------------------------------------------------------------ */

/* Ignorer espaces et commentaires '(* ... *)' */
void skip_whitespace_and_comments() {
    int c;  
    // Déclare une variable pour stocker chaque caractère lu

    while ((c = getchar()) != EOF) {
        // Lire un caractère dans l'entrée tant qu’on n'arrive pas à la fin du fichier
        if (isspace(c)) continue;
        // Si le caractère est un espace → l’ignorer et passer au suivant
        if (c == '(') {
            // Si le caractère est '(' il se peut que ce soit un commentaire "(* ... *)"
            int next = getchar();
            // Lire le caractère suivant pour vérifier si c'est vraiment le début d’un commentaire
            if (next == '*') {
                // Si on lit "(*", alors on entre dans un commentaire
                int prev = 0;
                // Variable pour mémoriser le caractère précédent (utile pour détecter "*)")
                while ((c = getchar()) != EOF) {
                    // Lire tous les caractères du commentaire jusqu’à la fin du fichier
                    if (prev == '*' && c == ')') break;
                    // Condition de fin de commentaire : on trouve la séquence "*)"
                    prev = c;
                    // Mémoriser le caractère actuel pour tester la séquence "*)"
                }
                continue; 
                // Le commentaire est fini → revenir au début du while pour reprendre l’analyse
            } 
            else {
                // Si "(" n’est pas suivi de "*" → ce n’est PAS un commentaire
                ungetc(next, stdin);
                // Remettre le second caractère dans le flux (car il fait partie du code)
                ungetc(c, stdin);
                // Remettre aussi '(' dans le flux : l'appelant doit le traiter comme un symbole normal
                return;
                // Quitter la procédure : on a trouvé un caractère non espace/commentaire
            }
        }
        ungetc(c, stdin);
        // Si ce n’est ni un espace, ni un commentaire → remettre le caractère lu pour qu’il soit traité ailleurs
        return;
    }
}


/* Liste des mots-clés */
typedef struct {                      //structure pour associer les mots-clés à leurs codes de token
    const char *word;
    TokenCode code;
} Keyword;

Keyword keywords[] = {             //Tous les mots-clés reconnus par le compilateur
    {"program", PROGRAM}, {"var", VAR}, {"integer", INTEGER}, {"char", CHAR},
    {"begin", BEGIN_}, {"end", END_}, {"if", IF_}, {"then", THEN},
    {"else", ELSE_}, {"while", WHILE_}, {"do", DO_},
    {"read", READ}, {"readln", READLN}, {"write", WRITE}, {"writeln", WRITELN}
};

char lexeme[MAX_ID_LEN];              /* lexème courant (identificateur) */
int num_value = 0;                    // valeur courante (nombre) */
TokenCode symbole; /* symbole courant */
FILE *fd = NULL;   /* fichier pour code intermédiaire */

/* Analyseur lexical : renvoie le token suivant (lit depuis stdin) */
TokenCode symbole_suivant() {
    skip_whitespace_and_comments();
    int c = getchar();               // Lire le prochain caractère après les espaces et commentaires
    if (c == EOF) return EOF_TOKEN; // Si fin de fichier, retourner le token EOF_TOKEN

    /* identificateur ou mot-clé */
    if (isalpha(c)) {           // Si le caractère est une lettre, on commence à lire un identificateur ou un mot-clé
        int i = 0;
        lexeme[i++] = (char)c;
        while ((c = getchar()) != EOF && isalnum(c)) {  // Lire les caractères suivants tant qu'ils sont alphanumériques
            if (i < MAX_ID_LEN - 1) lexeme[i++] = (char)c;  // Ajouter le caractère au lexème en cours
        }
        lexeme[i] = '\0';          // Terminer la chaîne du lexème avec un caractère nul
        if (c != EOF) ungetc(c, stdin); // Remettre le dernier caractère lu qui n'est pas alphanumérique

        /* comparer aux mots-clés */
        for (int k = 0; k < sizeof(keywords)/sizeof(keywords[0]); k++) {        
            if (strcmp(lexeme, keywords[k].word) == 0)
                return keywords[k].code;
        }

        /* sinon c'est un ID */
        insert_symbol(lexeme);
        return ID;
    }

    /* nombre (NB) */
    if (isdigit(c)) {   
        int val = c - '0';  // Initialiser la valeur numérique avec le premier chiffre
        while ((c = getchar()) != EOF && isdigit(c))    // Lire les chiffres suivants
            val = val * 10 + (c - '0');     // Construire la valeur entière
        if (c != EOF) ungetc(c, stdin);
        num_value = val;
        return NB;
    }

    /* symboles et opérateurs */
    switch (c) {
        case ';': return PTVIRG;
        case ':':
            if ((c = getchar()) == '=') return AFFECT;
            ungetc(c, stdin);
            return DEUXPTS;
        case ',': return VIRG;
        case '.': return POINT;
        case '(': return PARO;
        case ')': return PARF;
        case '+': return PLUS;
        case '-': return MOINS;
        case '*': return MUL;
        case '/': return DIV;
        case '%': return MOD;
        case '&':
            if ((c = getchar()) == '&') return ET;
            /* si pas '&' suivi, on remet et erreur plus bas */
            ungetc(c, stdin);  // remettre le caractère lu
            break;
        case '|':
            if ((c = getchar()) == '|') return OU;
            ungetc(c, stdin);
            break;
        case '=': return EGAL;
        case '<': {
            c = getchar();
            if (c == '=') return INFEG;
            if (c == '>') return DIFF;
            ungetc(c, stdin);
            return INF;
        }
        case '>': {
            c = getchar();
            if (c == '=') return SUPEG;
            ungetc(c, stdin);
            return SUP;
        }
    }

    /* si on arrive ici, caractère non reconnu => erreur */
    printf("Caractere non reconnu: %c\n", c);
    return EOF_TOKEN;
}

/* ------------------------------------------------------------
   Fonctions utilitaires pour génération et erreurs syntaxiques
   ------------------------------------------------------------ */
//Émet une instruction de code intermédiaire dans le fichier concerné et l'affiche également à l'écran.
void emettre(const char *instruction) {
    if (fd) fprintf(fd, "%s\n", instruction);
    printf(">>> %s\n", instruction);
}

//Gestion des erreurs syntaxiques : affiche un message et termine le programme.
void erreur() {
    printf("Erreur syntaxique. Token inattendu.\n");
    exit(1);
}

/* accepter : vérifie que le symbole courant est 'attendu' puis lit le suivant */
void accepter(TokenCode attendu) {
    if (symbole == attendu) symbole = symbole_suivant();
    else erreur();
    printf("Debug: accepté token %d\n", attendu); // Ligne de debug
}


//______________________________________________________________________________________________________________________________//

/* ------------------------------------------------------------
   Déclarations des prototypes pour l'analyse descendante
   (on retourne des DataType pour propager les types)
   ------------------------------------------------------------ */

DataType Facteur();
DataType Terme();
DataType Terme_();
DataType Exp_simple();
DataType Exp_simple_();
DataType Exp();
DataType Exp_();

/* prototypes des règles syntaxiques (void pour celles qui ne retournent pas de type) */
void P();
void Dcl();
void Dcl_();
void Liste_id(DataType type);
void Liste_id_(DataType type);
void Type(DataType *t);  //recoit un pointeur(adresse du type) pour modifier le type
void Inst_composee();
void Inst();
void Liste_inst();
void Liste_inst_();
void I();

/* ------------------------------------------------------------
   Implémentation de l'analyse descendante (basée sur la grammaire fournie)
   Chaque fonction suit la règle correspondante et effectue des contrôles sémantiques.
   ------------------------------------------------------------ */

/* P → program id ; Dcl Inst_composee . */
void P() {
    accepter(PROGRAM);
    accepter(ID);
    accepter(PTVIRG);
    Dcl();
    Inst_composee();
    accepter(POINT);
}

/* Dcl → var Liste_id : Type ; Dcl' */
void Dcl() {
    if (symbole == VAR) {
        accepter(VAR);
        DataType t;
        Liste_id(TYPE_NONE);
        accepter(DEUXPTS);
        Type(&t);  //&: adresse de t pour que Type puisse modifier t

        /* Appliquer le type aux identificateurs listés (nouvellement ajoutés en fin de table) */
        for (int i = nb_id - 1; i >= 0; i--) {
            if (table[i].type == TYPE_NONE && table[i].declared == 0) {
                table[i].type = t;   // Assigner le type
                table[i].declared = 1;    // Marquer comme déclaré
            }
        }

        accepter(PTVIRG);
        Dcl_();
    }
}

/* Dcl' → var Liste_id : Type ; Dcl' | ε */
void Dcl_() {
    if (symbole == VAR) {
        accepter(VAR);
        DataType t;
        Liste_id(TYPE_NONE);
        accepter(DEUXPTS);
        Type(&t);

        for (int i = nb_id - 1; i >= 0; i--) {
            if (table[i].type == TYPE_NONE && table[i].declared == 0) {
                table[i].type = t;
                table[i].declared = 1;
            }
        }

        accepter(PTVIRG);
        Dcl_();
    } /* else ε */
}

/* Liste_id → id Liste_id' */
void Liste_id(DataType type) {
    /* ici lexeme contient l'identifiant courant (ou l'ID a été repéré) */
    insert_symbol(lexeme); /* insère / retrouve l'id */
    accepter(ID);
    Liste_id_(type);
}

/* Liste_id' → , id Liste_id' | ε */
void Liste_id_(DataType type) {
    if (symbole == VIRG) {
        accepter(VIRG);
        insert_symbol(lexeme);
        accepter(ID);
        Liste_id_(type);
    } /* else ε */
}

/* Type → integer | char */
void Type(DataType *t) {
    if (symbole == INTEGER) { *t = TYPE_INTEGER; accepter(INTEGER); }
    else if (symbole == CHAR) { *t = TYPE_CHAR; accepter(CHAR); }
    else erreur();
    printf("Debug: Type reconnu %d\n", *t); // Ligne de debug
}

/* Inst_composee → begin Inst end */
void Inst_composee() {
    accepter(BEGIN_);
    Inst();
    accepter(END_);
}

/* Inst → Liste_inst | ε */
void Inst() {
    if (symbole == ID || symbole == IF_ || symbole == WHILE_ ||
        symbole == READ || symbole == READLN || symbole == WRITE || symbole == WRITELN) {
        Liste_inst();
    } /* else ε */
}

/* Liste_inst → I Liste_inst' */
void Liste_inst() {
    I();
    Liste_inst_();
}

/* Liste_inst' → ; I Liste_inst' | ε */
void Liste_inst_() {
    if (symbole == PTVIRG) {
        accepter(PTVIRG);
        /* Vérifier s'il y a une instruction après le ; */
        if (symbole == ID || symbole == IF_ || symbole == WHILE_ ||
            symbole == READ || symbole == READLN || symbole == WRITE || symbole == WRITELN) {
            I();
            Liste_inst_();
        } /* sinon epsilon (le ; est suivi de end ou autre chose) */
    } /* else ε */
}

/* I → id := Exp_simple 
     | if Exp then I else I 
     | while Exp do I 
     | read(id)
     | readln(id)
     | write(id)
     | writeln(id)
*/
void I() {

    /*  CAS 1 : Instruction d'affectation : id := Exp_simple  */
    if (symbole == ID) {

        /* Sauvegarde du nom de l’identificateur dans une variable locale */
        char id_name[MAX_ID_LEN];
        strcpy(id_name, lexeme);

        /* Recherche de l'identificateur dans la table des symboles */
        int idx = lookup_symbol(id_name);

        /* Vérifie qu’il a bien été déclaré */
        verifier_declared(id_name);

        /* Consomme le token ID */
        accepter(ID);

        /* Consomme le token := */
        accepter(AFFECT);

        /* Analyse l’expression à droite de := et récupère son type */
        DataType t_exp = Exp_simple();

        /* Vérification sémantique : l'expression doit avoir le même type que la variable */
        if (table[idx].type != t_exp)
            erreur_semantique("Affectation de type incompatible.");

        /* Génère une instruction intermédiaire AFFECT */
        char instr[100];
        sprintf(instr, "AFFECT %s", id_name);
        emettre(instr);
    } 

    /*  CAS 2 : Instruction IF ... THEN ... ELSE ... */
    else if (symbole == IF_) {

        /* Consomme le mot-clé IF */
        accepter(IF_);

        /* Analyse la condition IF et récupère son type */
        DataType t = Exp();

        /* Vérifie que la condition renvoie un entier (booléen 0/1) */
        if (t != TYPE_INTEGER)
            erreur_semantique("Condition IF doit etre un entier (0/1).");

        /* Génération de code intermédiaire : branchement conditionnel vers ELSE */
        emettre("BZ ELSE_LABEL");

        /* Consomme THEN */
        accepter(THEN);

        /* Analyse l'instruction du THEN */
        I();

        /* Génère un saut inconditionnel vers la fin du IF */
        emettre("BR END_IF");

        /* Étiquette ELSE */
        emettre("ELSE_LABEL:");

        /* Consomme ELSE */
        accepter(ELSE_);

        /* Analyse l'instruction du ELSE */
        I();

        /* Étiquette END_IF */
        emettre("END_IF:");
    } 

    /*  CAS 3 : Instruction WHILE Exp DO I  */
    else if (symbole == WHILE_) {

        /* Déclare des chaînes pour les labels */
        char label1[50], label2[50];
        char instr[100];

        /* Compteur statique pour générer des labels uniques */
        static int while_counter = 0;
        int current_while = while_counter++;

        /* Construit les labels WHILE_START_n et WHILE_END_n */
        sprintf(label1, "WHILE_START_%d", current_while);
        sprintf(label2, "WHILE_END_%d", current_while);

        /* Emission du label de début de boucle */
        emettre(label1);

        /* Consomme WHILE */
        accepter(WHILE_);

        /* Analyse l'expression conditionnelle du WHILE */
        DataType t = Exp();

        /* Vérifie que la condition est de type entier */
        if (t != TYPE_INTEGER)
            erreur_semantique("Condition WHILE doit etre un entier.");

        /* Émet un saut conditionnel vers la fin si condition = 0 */
        sprintf(instr, "BZ %s", label2);
        emettre(instr);

        /* Consomme DO */
        accepter(DO_);

        /* Analyse l'instruction à répéter */
        I();

        /* Génère un saut vers le début de la boucle */
        sprintf(instr, "BR %s", label1);
        emettre(instr);

        /* Étiquette de fin de boucle */
        emettre(label2);
    } 

    /*  CAS 4 : Instruction READ(id)  */
    else if (symbole == READ) {

        /* Consomme le mot-clé READ */
        accepter(READ);

        /* Consomme '(' */
        accepter(PARO);

        /* L'argument doit être un identificateur */
        if (symbole != ID) {
            erreur();
            printf("Debug: attendu ID après READ(\n");
        }

        /* Vérifie qu’il est déclaré */
        verifier_declared(lexeme);

        /* Sauvegarde du nom de l'identificateur */
        char id_name[MAX_ID_LEN];
        strcpy(id_name, lexeme);

        /* Consomme ID */
        accepter(ID);

        /* Consomme ')' */
        accepter(PARF);

        /* Génère l'instruction READ */
        char instr[100];
        sprintf(instr, "READ %s", id_name);
        emettre(instr);
    } 

    /*  CAS 5 : Instruction READLN(id)  */
    else if (symbole == READLN) {

        accepter(READLN);
        accepter(PARO);

        if (symbole != ID) {
            erreur();
            printf("Debug: attendu ID après READLN(\n");
        }

        verifier_declared(lexeme);

        char id_name[MAX_ID_LEN];
        strcpy(id_name, lexeme);

        accepter(ID);
        accepter(PARF);

        char instr[100];
        sprintf(instr, "READLN %s", id_name);
        emettre(instr);
    } 

    /*  CAS 6 : Instruction WRITE(id)  */
    else if (symbole == WRITE) {

        accepter(WRITE);
        accepter(PARO);

        if (symbole != ID) {
            erreur();
            printf("Debug: attendu ID après WRITE(\n");
        }

        verifier_declared(lexeme);

        char id_name[MAX_ID_LEN];
        strcpy(id_name, lexeme);

        accepter(ID);
        accepter(PARF);

        char instr[100];
        sprintf(instr, "WRITE %s", id_name);
        emettre(instr);
    } 

    /*  CAS 7 : Instruction WRITELN(id)  */
    else if (symbole == WRITELN) {

        accepter(WRITELN);
        accepter(PARO);

        if (symbole != ID) {
            erreur();
            printf("Debug: attendu ID après WRITELN(\n");
        }

        verifier_declared(lexeme);

        char id_name[MAX_ID_LEN];
        strcpy(id_name, lexeme);

        accepter(ID);
        accepter(PARF);

        char instr[100];
        sprintf(instr, "WRITELN %s", id_name);
        emettre(instr);
    } 

    /* SI AUCUN CAS NE CORRESPOND, C’EST UNE ERREUR SYNTAXIQUE */
    else {
        erreur();
        printf("Debug: instruction inattendue\n");
    }
}


/* ------------------ Expressions et propagation des types ------------------ */

/* Exp → Exp_simple Exp' */
DataType Exp() {
    DataType t1 = Exp_simple();    /* Analyse la première partie de l'expression : Exp_simple */
    DataType t2 = Exp_();   /* Analyse la suite éventuelle : opérateurs de comparaison via Exp' */
    /* Si Exp' ne contient aucun opérateur (pas de comparaison) alors le type final est simplement celui de Exp_simple */
    if (t2 == TYPE_NONE)
        return t1;
    /* Si Exp' a reconnu un opérateur de comparaison (=, <>, <, <=, >, >=),alors l’expression entière devient de type entier (booléen, 0/1) */
    return TYPE_INTEGER;
}


/* Exp' → oprel Exp_simple | ε */
DataType Exp_() {
    if (symbole == EGAL || symbole == DIFF || symbole == INF || symbole == INFEG ||
        symbole == SUP || symbole == SUPEG) {
        TokenCode oprel = symbole;
        symbole = symbole_suivant();
        DataType t = Exp_simple();
        return TYPE_INTEGER;
    }
    return TYPE_NONE;
}

/* Exp_simple → Terme Exp_simple' */
DataType Exp_simple() {
    DataType t = Terme();
    DataType t2 = Exp_simple_();
    if (t2 == TYPE_NONE) return t;
    if (t != t2) erreur_semantique("Types incompatibles dans l'expression.");  // Vérification de compatibilité des types
    printf("Debug: Exp_simple types matched: %d\n", t); // Ligne de debug
    return t;
}

/* Exp_simple' → opadd Terme Exp_simple' | ε */
DataType Exp_simple_() {
    if (symbole == PLUS || symbole == MOINS || symbole == OU) {
        TokenCode op = symbole;
        symbole = symbole_suivant();
        DataType t = Terme();
        DataType t2 = Exp_simple_();
        if (t2 == TYPE_NONE) return t;
        if (t != t2) erreur_semantique("Types incompatibles dans l'expression.");
        printf("Debug: Exp_simple_ types matched: %d\n", t); // Ligne de debug
        return t;
    }
    return TYPE_NONE;
}

/* Terme → Facteur Terme' */
DataType Terme() {
    DataType t = Facteur();
    DataType t2 = Terme_();
    if (t2 == TYPE_NONE) return t;
    if (t != t2) erreur_semantique("Types incompatibles dans le terme.");
    printf("Debug: Terme types matched: %d\n", t); // Ligne de debug
    return t;
}

/* Terme' → opmul Facteur Terme' | ε */
DataType Terme_() {
    if (symbole == MUL || symbole == DIV || symbole == MOD || symbole == ET) {
        TokenCode op = symbole;
        symbole = symbole_suivant();
        DataType t = Facteur();
        DataType t2 = Terme_();
        if (t2 == TYPE_NONE) return t;
        if (t != t2) erreur_semantique("Types incompatibles dans le terme.");
        printf("Debug: Terme_ types matched: %d\n", t); // Ligne de debug
        return t;
    }
    return TYPE_NONE;
}

/* Facteur → id | nb | (Exp) */
DataType Facteur() {
    /* Cas 1 : le facteur est un identificateur */
    if (symbole == ID) {
        /* On sauvegarde le nom de l'identificateur */
        char id_name[MAX_ID_LEN];
        strcpy(id_name, lexeme);
        /* On cherche cet identificateur dans la table des symboles */
        int idx = lookup_symbol(id_name);
        verifier_declared(id_name);   /* Vérification : l'identificateur doit être déclaré */
        DataType t = table[idx].type;     /* On récupère son type */
        accepter(ID);    /* On consomme le token ID */

        /* Génération d'instruction : charger la variable */
        char instr[100];
        sprintf(instr, "LOAD %s", id_name);
        emettre(instr);

        /* Le type du facteur est celui de la variable */
        return t;
    }

    /* Cas 2 : le facteur est un nombre (NB) */
    else if (symbole == NB) {
        int val = num_value;
        accepter(NB);

        /* Génération du code intermédiaire : LOADI valeur immédiate */
        char instr[100];
        sprintf(instr, "LOADI %d", val);
        emettre(instr);

        /* Un nombre entier est forcément de type entier */
        return TYPE_INTEGER;
    }

    /* Cas 3 : le facteur est parenthésé → (Exp) */
    else if (symbole == PARO) {
        accepter(PARO);

        /* On analyse l'expression à l’intérieur des parenthèses */
        DataType t = Exp();
      
        accepter(PARF);

        /* Le type est celui de l'expression interne */
        return t;
    }

    /* Si aucun des cas ne correspond → erreur syntaxique */
    else {
        erreur();
        printf("Debug: Facteur inattendu\n");
    }

    /* Jamais atteint, sert juste à satisfaire le compilateur */
    return TYPE_NONE;
}


/* ------------------------------------------------------------
   MAIN : ouvre le fichier, initialise, lance l'analyse et ferme
   ------------------------------------------------------------ */
int main(int argc, char *argv[]) {
    const char *filename = "exemple.txt";
    if (argc > 1) filename = argv[1];

    /* rediriger stdin vers le fichier source */
    FILE *source_file = freopen(filename, "r", stdin);
    if (!source_file) {
        fprintf(stderr, "Impossible d'ouvrir %s\n", filename);
        return 1;
    }

    /* ouvrir fichier de sortie pour le code intermédiaire */
    fd = fopen("codeInterm.txt", "w");
    if (fd == NULL) {
        fprintf(stderr, "Attention : impossible de creer le fichier 'codeInterm.txt'\n");
        /* mais on continue, emettre() affichera à l'écran */
    }

    /* initialiser le premier token */
    symbole = symbole_suivant();

    /* lancer l'analyse syntaxique + sémantique */
    P();

    /* affichage final et table des symboles */
    printf("\n=== Analyse terminee avec succes ===\n");
    printf("\n=== Table des identificateurs ===\n");
    for (int i = 0; i < nb_id; i++) {
        printf("%d : %s\t type: %s\t declared: %d\n", i, table[i].name,
               (table[i].type == TYPE_INTEGER ? "integer" : 
                (table[i].type == TYPE_CHAR ? "char" : "none")),
               table[i].declared);
    }

    if (fd) fclose(fd);
    if (source_file != stdin) fclose(source_file);
    return 0;
}