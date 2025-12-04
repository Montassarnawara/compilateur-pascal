# Guide de Référence Rapide - Analyseur de Code

## 📁 Fichiers du Projet

```
mini project/
├── analyseur lexicale.c      (Code source principal - 516 lignes)
├── analyseur_lexicale.exe    (Exécutable compilé)
├── README.md                 (Documentation complète)
├── EXEMPLES_OUTPUT.md        (Exemples de sorties)
├── fichier.txt              (Exemple 1 - IF/ELSE)
├── exemple2.txt             (Exemple 2 - Addition)
├── exemple3.txt             (Exemple 3 - Boucle WHILE)
├── exemple4.txt             (Exemple 4 - Multiplication)
├── exemple5.txt             (Exemple 5 - Lecture/Maximum)
├── exemple_complexe.txt     (Exemple 6 - IF imbriqués)
└── codeInterm.txt           (Fichier de sortie généré)
```

---

## ⚡ Commandes Essentielles

### Compilation
```bash
cd "C:\Users\lapte\OneDrive - ensi-uma.tn\Bureau\comb\mini project"
gcc "analyseur lexicale.c" -o "analyseur_lexicale.exe"
```

### Exécution
```bash
# Utiliser fichier.txt par défaut
.\analyseur_lexicale.exe

# Spécifier un fichier
.\analyseur_lexicale.exe exemple2.txt
.\analyseur_lexicale.exe exemple3.txt
```

---

## 🎯 Structure d'un Programme Valide

```pascal
program nom_programme;          ← Obligatoire
var x, y, z : integer;         ← Déclarations (optionnel)
begin                          ← Début du programme
  x := 5;                      ← Instructions
  y := x + 3;
  writeln(y);
end.                           ← Point final obligatoire
```

---

## 📝 Syntaxe Acceptée

### Déclarations
```pascal
var x : integer;                    ← Une variable
var a, b, c : integer;             ← Plusieurs variables
var name : char;                    ← Type caractère
```

### Affectations
```pascal
x := 10;                           ← Constante
y := x;                            ← Variable
z := x + y * 2;                    ← Expression
```

### Structures de Contrôle
```pascal
if condition then instruction else instruction;
while condition do instruction;
```

### Entrées/Sorties
```pascal
read(x);                           ← Lecture
readln(x);                         ← Lecture avec retour ligne
write(x);                          ← Écriture
writeln(x);                        ← Écriture avec retour ligne
```

### Opérateurs

**Arithmétiques :** `+` `-` `*` `/` `%`

**Relationnels :** `=` `<>` `<` `<=` `>` `>=`

**Logiques :** `&&` (ET), `||` (OU)

---

## 🔍 Instructions de Code Intermédiaire

| Instruction | Signification | Exemple Usage |
|------------|---------------|---------------|
| `PUSH n` | Empiler constante | `PUSH 5` |
| `LOAD var` | Charger variable | `LOAD x` |
| `AFFECT var` | Affecter à variable | `AFFECT y` |
| `ADD` | Addition | `a + b` |
| `SUB` | Soustraction | `a - b` |
| `MUL` | Multiplication | `a * b` |
| `DIV` | Division | `a / b` |
| `MOD` | Modulo | `a % b` |
| `AND` | ET logique | `a && b` |
| `OR` | OU logique | `a \|\| b` |
| `CMP_EQ` | Égalité | `a = b` |
| `CMP_NE` | Différent | `a <> b` |
| `CMP_LT` | Inférieur | `a < b` |
| `CMP_LE` | Inférieur ou égal | `a <= b` |
| `CMP_GT` | Supérieur | `a > b` |
| `CMP_GE` | Supérieur ou égal | `a >= b` |
| `BZ label` | Saut si zéro | IF structure |
| `BR label` | Saut inconditionnel | IF/WHILE |
| `label:` | Étiquette | Points de saut |
| `READ var` | Lire entrée | `read(x)` |
| `READLN var` | Lire avec newline | `readln(x)` |
| `WRITE var` | Écrire sortie | `write(x)` |
| `WRITELN var` | Écrire avec newline | `writeln(x)` |

---

## 💡 Exemples Rapides

### Addition Simple
```pascal
program add;
var x : integer;
begin
  x := 5 + 3;
  writeln(x);
end.
```
**Output:** `PUSH 5` `PUSH 3` `ADD` `AFFECT x` `WRITELN x`

### Boucle
```pascal
program loop;
var i : integer;
begin
  i := 0;
  while i < 5 do i := i + 1;
  writeln(i);
end.
```
**Output:** Génère `WHILE_START`, `CMP_LT`, `BZ`, `BR`

### Condition
```pascal
program cond;
var x : integer;
begin
  x := 10;
  if x > 5 then writeln(x) else x := 0;
end.
```
**Output:** Génère `CMP_GT`, `BZ ELSE_LABEL`, `BR END_IF`

---

## ❌ Erreurs Courantes

### 1. Point-virgule manquant
```pascal
x := 5    ← ERREUR : manque ;
y := 3;
```
**Correction :** `x := 5;`

### 2. Point final manquant
```pascal
begin
  x := 5;
end     ← ERREUR : manque .
```
**Correction :** `end.`

### 3. Begin sans End
```pascal
program test;
begin
  x := 5;
← ERREUR : manque end.
```
**Correction :** Ajouter `end.`

### 4. Mot-clé en majuscule
```pascal
BEGIN    ← ERREUR : doit être en minuscule
  x := 5;
end.
```
**Correction :** `begin`

### 5. Affectation incorrecte
```pascal
x = 5;   ← ERREUR : utiliser :=
```
**Correction :** `x := 5;`

---

## 🐛 Débogage

### Message d'erreur typique :
```
Erreur syntaxique !
Symbole inattendu: 'xxx' (code=N)
```

### Étapes de résolution :
1. Vérifier la ligne mentionnée
2. Vérifier les `;` avant et après
3. Vérifier les paires `begin`/`end`
4. Vérifier les parenthèses `()` équilibrées
5. Vérifier que tous les mots-clés sont en minuscules

---

## 📊 Table de Priorité des Opérateurs

| Priorité | Opérateurs | Description |
|----------|-----------|-------------|
| 1 (haute) | `*` `/` `%` `&&` | Multiplication, Division, Modulo, ET |
| 2 | `+` `-` `\|\|` | Addition, Soustraction, OU |
| 3 (basse) | `=` `<>` `<` `<=` `>` `>=` | Comparaisons |

**Exemple :**
- `2 + 3 * 4` = `2 + (3 * 4)` = `2 + 12` = `14`
- `10 - 2 + 3` = `(10 - 2) + 3` = `8 + 3` = `11`

---

## 🎓 Comprendre le Code Intermédiaire

### Exemple : `x := a + b`

**Code source :**
```pascal
x := a + b;
```

**Code intermédiaire généré :**
```
LOAD a      ← Charger a sur la pile
LOAD b      ← Charger b sur la pile
ADD         ← Additionner (dépile 2, empile résultat)
AFFECT x    ← Affecter le résultat à x
```

**État de la pile :**
```
Étape 1 : []           (vide)
Étape 2 : [5]          (après LOAD a, si a=5)
Étape 3 : [5, 3]       (après LOAD b, si b=3)
Étape 4 : [8]          (après ADD)
Étape 5 : []           (après AFFECT x, x=8)
```

---

## 🔄 Structure IF-THEN-ELSE

**Code source :**
```pascal
if x > 5 then
  y := 1
else
  y := 0;
```

**Code intermédiaire :**
```
LOAD x
PUSH 5
CMP_GT              ← Compare x > 5
BZ ELSE_LABEL       ← Si faux, aller à ELSE
PUSH 1              ← Branche THEN
AFFECT y
BR END_IF           ← Sauter ELSE
ELSE_LABEL:         ← Début du ELSE
PUSH 0
AFFECT y
END_IF:             ← Fin du IF
```

---

## 🔁 Structure WHILE-DO

**Code source :**
```pascal
while i < 10 do
  i := i + 1;
```

**Code intermédiaire :**
```
WHILE_START:        ← Début de la boucle
LOAD i
PUSH 10
CMP_LT              ← i < 10 ?
BZ WHILE_END        ← Si faux, sortir
LOAD i              ← Corps de la boucle
PUSH 1
ADD
AFFECT i
BR WHILE_START      ← Retour au début
WHILE_END:          ← Sortie de la boucle
```

---

## 📈 Performance

- **Taille du code source :** ~500 lignes de C
- **Temps de compilation :** < 1 seconde
- **Temps d'analyse :** < 0.1 seconde pour petits programmes
- **Taille max table symboles :** 100 identificateurs
- **Longueur max identificateur :** 50 caractères

---

## ✅ Checklist Avant Test

- [ ] Tous les mots-clés en minuscules
- [ ] Programme commence par `program nom;`
- [ ] Variables déclarées avec `var`
- [ ] Bloc d'instructions entre `begin` et `end`
- [ ] Chaque instruction se termine par `;`
- [ ] Programme se termine par `.`
- [ ] Parenthèses équilibrées
- [ ] Chaque `if` a un `then` et un `else`
- [ ] Chaque `while` a un `do`

---

## 🚀 Pour Aller Plus Loin

### Améliorations Possibles :
1. ✅ Génération de code machine
2. ✅ Optimisation du code intermédiaire
3. ✅ Gestion des tableaux
4. ✅ Fonctions et procédures
5. ✅ Analyse sémantique (vérification de types)
6. ✅ Meilleurs messages d'erreur avec numéros de ligne

---

## 📞 Support

Pour toute question sur le projet :
- Consulter `README.md` pour la documentation complète
- Consulter `EXEMPLES_OUTPUT.md` pour les exemples détaillés
- Vérifier les erreurs de compilation avec `get_errors`

---

**Version :** 1.0  
**Date :** 30 Novembre 2025  
**Cours :** Compilation - ENSI UMA  

