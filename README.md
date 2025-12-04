# 🔧 Compilateur Pascal - Analyseur Lexical et Syntaxique

**Créé par : Montassar Nawara**  
**Institution : ENSI UMA**  
**Cours : Compilation**

---

## 📋 Description du Projet

Ce projet implémente un **compilateur simplifié** pour un langage de type Pascal. Il effectue :
1. **Analyse Lexicale** : Reconnaissance des tokens (mots-clés, identificateurs, nombres, opérateurs)
2. **Analyse Syntaxique** : Vérification de la structure grammaticale du programme
3. **Génération de Code Intermédiaire** : Production de code à 3 adresses

---

## 🏗️ Architecture du Code

### 1. **Définitions des Tokens** (lignes 19-30)

```c
typedef enum {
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
```

**Explication** : Cette énumération définit tous les types de tokens reconnus par l'analyseur :
- Mots-clés : `program`, `var`, `begin`, `end`, etc.
- Opérateurs : `+`, `-`, `*`, `/`, `:=`, `=`, `<`, `>`, etc.
- Symboles spéciaux : `;`, `,`, `.`, `(`, `)`, etc.

---

### 2. **Table des Symboles** (lignes 33-49)

```c
typedef struct {
    char name[MAX_ID_LEN];
} Symbol;

Symbol table[MAX_SYMBOLS];
int nb_id = 0;

int insert_symbol(const char *name) {
    // Vérifie si l'identificateur existe déjà
    for (int i = 0; i < nb_id; i++)
        if (strcmp(table[i].name, name) == 0)
            return i;
    // Sinon, l'ajoute à la table
    if (nb_id < MAX_SYMBOLS) {
        strcpy(table[nb_id].name, name);
        return nb_id++;
    }
}
```

**Explication** : La table des symboles stocke tous les identificateurs (variables, noms de programmes) rencontrés. Elle évite les doublons et permet de retrouver rapidement un identificateur.

---

### 3. **Table des Mots-Clés** (lignes 58-64)

```c
Keyword keywords[] = {
    {"program", PROGRAM}, {"var", VAR}, {"integer", INTEGER}, {"char", CHAR},
    {"begin", BEGIN_}, {"end", END_}, {"if", IF_}, {"then", THEN},
    {"else", ELSE_}, {"while", WHILE_}, {"do", DO_},
    {"read", READ}, {"readln", READLN}, {"write", WRITE}, {"writeln", WRITELN},
    {NULL, 0}
};
```

**Explication** : Cette table permet de distinguer les mots-clés du langage des identificateurs normaux. Quand on lit un mot, on vérifie s'il est dans cette table.

---

### 4. **Analyseur Lexical** (lignes 103-172)

#### 4.1 Fonction `skip_whitespace_and_comments()`

```c
void skip_whitespace_and_comments() {
    int c;
    while ((c = getchar()) != EOF) {
        if (isspace(c)) continue;  // Ignorer espaces, tabs, retours à la ligne
        if (c == '(') {
            int next = getchar();
            if (next == '*') {
                // Commentaire (* ... *)
                int prev = 0;
                while ((c = getchar()) != EOF) {
                    if (prev == '*' && c == ')') break;
                    prev = c;
                }
                continue;
            } else {
                ungetc(next, stdin);
                ungetc(c, stdin);
                return;
            }
        }
        ungetc(c, stdin);
        return;
    }
}
```

**Explication** : Ignore les espaces, tabs, retours à la ligne et les commentaires `(* ... *)` de style Pascal.

#### 4.2 Fonction `symbole_suivant()`

```c
TokenCode symbole_suivant() {
    skip_whitespace_and_comments();
    int c = getchar();
    
    // 1. Identificateurs et mots-clés
    if (isalpha(c)) {
        // Lire tout le mot
        lexeme[i++] = (char)c;
        while (isalnum(c)) lexeme[i++] = (char)c;
        
        // Vérifier si c'est un mot-clé
        for (int k = 0; keywords[k].word != NULL; k++)
            if (strcmp(lexeme, keywords[k].word) == 0)
                return keywords[k].code;
        
        // Sinon, c'est un identificateur
        return ID;
    }
    
    // 2. Nombres
    if (isdigit(c)) {
        int val = c - '0';
        while (isdigit(c))
            val = val * 10 + (c - '0');
        num_value = val;
        return NB;
    }
    
    // 3. Opérateurs et symboles
    switch (c) {
        case ';': return PTVIRG;
        case ':':
            if (getchar() == '=') return AFFECT;  // :=
            return DEUXPTS;
        case '+': return PLUS;
        case '-': return MOINS;
        case '*': return MUL;
        // ... etc
    }
}
```

**Explication** : Lit le prochain token dans le flux d'entrée et retourne son code.

---

### 5. **Génération de Code Intermédiaire** (lignes 177-184)

```c
void emettre(const char *instruction) {
    if (fd != NULL) {
        fprintf(fd, "%s\n", instruction);  // Écrire dans le fichier
    }
    printf(">>> %s\n", instruction);  // Afficher à l'écran
}
```

**Explication** : Cette fonction écrit une instruction de code intermédiaire à la fois dans le fichier `codeInterm.txt` et à l'écran.

---

### 6. **Analyseur Syntaxique Descendant Récursif**

#### 6.1 Règle P (Programme principal)

```c
/* P → program id ; Dcl Inst_composee . */
void P() {
    accepter(PROGRAM);      // Mot-clé "program"
    accepter(ID);           // Nom du programme
    accepter(PTVIRG);       // Point-virgule
    Dcl();                  // Déclarations des variables
    Inst_composee();        // Instructions entre begin...end
    accepter(POINT);        // Point final
}
```

**Explication** : Vérifie la structure globale du programme.

#### 6.2 Règle Dcl (Déclarations)

```c
/* Dcl → var Liste_id : Type ; Dcl' */
void Dcl() {
    if (symbole == VAR) {
        accepter(VAR);
        Liste_id();      // x, y, z
        accepter(DEUXPTS);   // :
        Type();          // integer ou char
        accepter(PTVIRG);    // ;
        Dcl_();          // Autres déclarations possibles
    }
}
```

**Explication** : Gère les déclarations de variables du type : `var x, y : integer;`

#### 6.3 Règle I (Instructions)

```c
void I() {
    if (symbole == ID) {
        // Affectation : x := expression
        char id_name[MAX_ID_LEN];
        strcpy(id_name, lexeme);
        accepter(ID);
        accepter(AFFECT);
        Exp_simple();
        sprintf(instr, "AFFECT %s", id_name);
        emettre(instr);
        
    } else if (symbole == IF_) {
        // If-then-else
        accepter(IF_);
        Exp();
        emettre("BZ ELSE_LABEL");     // Branch if Zero (si faux)
        accepter(THEN);
        I();
        emettre("BR END_IF");         // Branch inconditionnelle
        emettre("ELSE_LABEL:");
        accepter(ELSE_);
        I();
        emettre("END_IF:");
        
    } else if (symbole == WHILE_) {
        // Boucle while
        emettre("WHILE_START:");
        accepter(WHILE_);
        Exp();
        emettre("BZ WHILE_END");      // Si faux, sortir de la boucle
        accepter(DO_);
        I();
        emettre("BR WHILE_START");    // Retour au début
        emettre("WHILE_END:");
        
    } else if (symbole == WRITELN) {
        // Écriture
        accepter(WRITELN);
        accepter(PARO);
        strcpy(id_name, lexeme);
        accepter(ID);
        accepter(PARF);
        sprintf(instr, "WRITELN %s", id_name);
        emettre(instr);
    }
    // ... autres instructions
}
```

**Explication** : Génère le code intermédiaire pour chaque type d'instruction.

#### 6.4 Règles d'Expressions

```c
/* Exp_simple' → opadd Terme Exp_simple' | ε */
void Exp_simple_() {
    if (symbole == PLUS || symbole == MOINS || symbole == OU) {
        TokenCode op = symbole;
        symbole = symbole_suivant();
        Terme();
        switch(op) {
            case PLUS: emettre("ADD"); break;
            case MOINS: emettre("SUB"); break;
            case OU: emettre("OR"); break;
        }
        Exp_simple_();  // Récursif pour chaîner les opérations
    }
}
```

**Explication** : Gère les opérations arithmétiques avec la bonne priorité.

---

## 🔧 Format du Code Intermédiaire

### Instructions de base :

| Instruction | Description | Exemple |
|------------|-------------|---------|
| `PUSH n` | Empiler une constante | `PUSH 5` |
| `LOAD x` | Charger la valeur de x | `LOAD x` |
| `AFFECT x` | Affecter le sommet de la pile à x | `AFFECT y` |
| `ADD` | Addition (dépile 2, empile résultat) | `ADD` |
| `SUB` | Soustraction | `SUB` |
| `MUL` | Multiplication | `MUL` |
| `DIV` | Division | `DIV` |
| `CMP_EQ` | Comparaison égalité | `CMP_EQ` |
| `CMP_LT` | Comparaison < | `CMP_LT` |
| `CMP_GT` | Comparaison > | `CMP_GT` |
| `BZ label` | Branchement si zéro | `BZ ELSE_LABEL` |
| `BR label` | Branchement inconditionnel | `BR END_IF` |
| `WRITELN x` | Afficher x | `WRITELN x` |
| `READ x` | Lire dans x | `READ x` |

---

## 📝 Exemples de Programmes

### Exemple 1 : Programme Simple (fichier.txt actuel)

**Code source :**
```pascal
program p;
var x, y : integer;
begin
  x := 1;
  y := x + 2;
  if y > 2 then x := x + 1 else x := 0;
  writeln(x);
end.
```

**Code intermédiaire généré :**
```
PUSH 1
AFFECT x
LOAD x
PUSH 2
ADD
AFFECT y
LOAD y
PUSH 2
CMP_GT
BZ ELSE_LABEL
LOAD x
PUSH 1
ADD
AFFECT x
BR END_IF
ELSE_LABEL:
PUSH 0
AFFECT x
END_IF:
WRITELN x
```

**Explication ligne par ligne :**
1. `PUSH 1` : Empiler la constante 1
2. `AFFECT x` : Affecter à x (x := 1)
3. `LOAD x` : Charger x sur la pile
4. `PUSH 2` : Empiler 2
5. `ADD` : Additionner (x + 2)
6. `AFFECT y` : Affecter à y (y := x + 2)
7-9. Charger y, comparer avec 2, tester si >
10. `BZ ELSE_LABEL` : Si faux, aller à ELSE
11-14. Branche THEN : x := x + 1
15. `BR END_IF` : Sauter le ELSE
16-18. Branche ELSE : x := 0
19-20. Fin du IF et affichage

---

### Exemple 2 : Addition Simple (exemple2.txt)

**Code source :**
```pascal
program exemple2;
var a, b, resultat : integer;
begin
  a := 10;
  b := 20;
  resultat := a + b;
  writeln(resultat);
end.
```

**Code intermédiaire généré :**
```
PUSH 10
AFFECT a
PUSH 20
AFFECT b
LOAD a
LOAD b
ADD
AFFECT resultat
WRITELN resultat
```

**Explication :**
- Affectations simples de constantes
- Addition de deux variables
- Résultat attendu : 30

---

### Exemple 3 : Boucle While (exemple3.txt)

**Code source :**
```pascal
program exemple3;
var n, compteur : integer;
begin
  n := 5;
  compteur := 0;
  while compteur < n do compteur := compteur + 1;
  writeln(compteur);
end.
```

**Code intermédiaire généré :**
```
PUSH 5
AFFECT n
PUSH 0
AFFECT compteur
WHILE_START:
LOAD compteur
LOAD n
CMP_LT
BZ WHILE_END
LOAD compteur
PUSH 1
ADD
AFFECT compteur
BR WHILE_START
WHILE_END:
WRITELN compteur
```

**Explication :**
- `WHILE_START:` : Étiquette de début de boucle
- `CMP_LT` : Compare compteur < n
- `BZ WHILE_END` : Si faux (compteur >= n), sortir de la boucle
- `BR WHILE_START` : Retour au début de la boucle
- Résultat attendu : 5

---

### Exemple 4 : Multiplication et Priorité (exemple4.txt)

**Code source :**
```pascal
program exemple4;
var x, y, z : integer;
begin
  x := 3;
  y := 4;
  z := x * y + 2;
  if z > 10 then writeln(z) else writeln(x);
end.
```

**Code intermédiaire généré :**
```
PUSH 3
AFFECT x
PUSH 4
AFFECT y
LOAD x
LOAD y
MUL
PUSH 2
ADD
AFFECT z
LOAD z
PUSH 10
CMP_GT
BZ ELSE_LABEL
WRITELN z
BR END_IF
ELSE_LABEL:
WRITELN x
END_IF:
```

**Explication :**
- La multiplication est effectuée AVANT l'addition (respect de la priorité)
- `x * y = 3 * 4 = 12`
- `12 + 2 = 14`
- `14 > 10` est vrai, donc affiche z (14)

---

### Exemple 5 : Lecture et Maximum (exemple5.txt)

**Code source :**
```pascal
program exemple5;
var a, b : integer;
begin
  read(a);
  read(b);
  if a > b then 
    write(a) 
  else 
    write(b);
end.
```

**Code intermédiaire généré :**
```
READ a
READ b
LOAD a
LOAD b
CMP_GT
BZ ELSE_LABEL
WRITE a
BR END_IF
ELSE_LABEL:
WRITE b
END_IF:
```

**Explication :**
- Lecture de deux valeurs depuis l'entrée
- Comparaison et affichage du maximum
- Exemple : si a=15 et b=10, affiche 15

---

## 🚀 Utilisation

### Compiler le projet :
```bash
cd "C:\Users\lapte\OneDrive - ensi-uma.tn\Bureau\comb\mini project"
gcc "analyseur lexicale.c" -o "analyseur_lexicale.exe"
```

### Exécuter avec différents fichiers :
```bash
# Exemple par défaut (fichier.txt)
.\analyseur_lexicale.exe

# Exemple spécifique
.\analyseur_lexicale.exe exemple2.txt
.\analyseur_lexicale.exe exemple3.txt
.\analyseur_lexicale.exe exemple4.txt
.\analyseur_lexicale.exe exemple5.txt
```

### Fichiers générés :
- **codeInterm.txt** : Contient le code intermédiaire généré
- Le code est aussi affiché à l'écran avec le préfixe `>>>`

---

## 📊 Grammaire Complète

```
P → program id ; Dcl Inst_composee .

Dcl → var Liste_id : Type ; Dcl' | ε
Dcl' → var Liste_id : Type ; Dcl' | ε

Liste_id → id Liste_id'
Liste_id' → , id Liste_id' | ε

Type → integer | char

Inst_composee → begin Inst end
Inst → Liste_inst | ε

Liste_inst → I Liste_inst'
Liste_inst' → ; I Liste_inst' | ε

I → id := Exp_simple
  | if Exp then I else I
  | while Exp do I
  | read(id) | readln(id)
  | write(id) | writeln(id)

Exp → Exp_simple Exp'
Exp' → oprel Exp_simple | ε

Exp_simple → Terme Exp_simple'
Exp_simple' → opadd Terme Exp_simple' | ε

Terme → Facteur Terme'
Terme' → opmul Facteur Terme' | ε

Facteur → id | nb | (Exp_simple)

oprel → = | <> | < | <= | > | >=
opadd → + | - | ||
opmul → * | / | % | &&
```

---

## 🎯 Points Clés du Code

### Correction Importante : Gestion du `;` optionnel

Dans `Liste_inst_()`, on vérifie s'il y a une instruction après le `;` avant de l'appeler :

```c
void Liste_inst_() {
    if (symbole == PTVIRG) {
        accepter(PTVIRG);
        // Vérifier s'il y a une instruction après le ;
        if (symbole == ID || symbole == IF_ || symbole == WHILE_ ||
            symbole == READ || symbole == READLN || 
            symbole == WRITE || symbole == WRITELN) {
            I();
            Liste_inst_();
        } /* sinon epsilon (le ; est suivi de end) */
    }
}
```

**Pourquoi ?** Dans Pascal, on peut avoir un `;` optionnel avant `end` :
```pascal
begin
  x := 1;
  y := 2;   ← Dernier point-virgule optionnel
end.
```

Sans cette vérification, le programme essaierait de lire une instruction après le dernier `;` et trouverait `end`, causant une erreur.

---

## 🐛 Débogage

Si vous rencontrez une erreur, le programme affiche :
```
Erreur syntaxique !
Symbole inattendu: 'xxx' (code=N)
```

**Solutions communes :**
1. Vérifier que tous les mots-clés sont en minuscules
2. Vérifier les `;` manquants ou en trop
3. Vérifier que chaque `begin` a un `end` correspondant
4. Vérifier que le programme se termine par `.`

---

## 📚 Ressources

- **Fichier source** : `version_finale.cpp`
- **Exemples de test** : Dossier `test_code_pascal/`
  - `exemple2.txt` à `exemple5.txt` : Exemples fonctionnels
  - `exemple_complexe.txt` : Programme avec boucles et conditions
  - `erreur_syntaxe1.txt` à `erreur_syntaxe6.txt` : Tests d'erreurs syntaxiques
  - `erreur_type1.txt` et `erreur_type2.txt` : Tests d'erreurs de typage
- **Sortie** : `codeInterm.txt`
- **Documentation** : `GUIDE_REFERENCE.md`, `GUIDE_COMPILATION_TEST.md`, `EXEMPLES_OUTPUT.md`

---

## 👨‍💻 Auteur

**Montassar Nawara**  
École Nationale des Sciences de l'Informatique (ENSI UMA)  
Projet réalisé dans le cadre du cours de Compilation

---

## 📄 Licence

Ce projet est réalisé à des fins éducatives dans le cadre du programme de l'ENSI UMA.

