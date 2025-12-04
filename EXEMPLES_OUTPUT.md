# Exemples de Code Intermédiaire Généré

Ce fichier montre tous les exemples et leurs sorties dans codeInterm.txt

---

## Exemple 1 : Programme avec IF-ELSE (fichier.txt)

### Code Source :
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

### Output dans codeInterm.txt :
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

### Trace d'exécution (simulée) :
- Pile après PUSH 1 : [1]
- x = 1
- Pile après LOAD x, PUSH 2 : [1, 2]
- Pile après ADD : [3]
- y = 3
- Comparaison : 3 > 2 ? Oui
- Branche THEN exécutée : x = x + 1 = 1 + 1 = 2
- Affichage : 2

---

## Exemple 2 : Addition Simple (exemple2.txt)

### Code Source :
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

### Output dans codeInterm.txt :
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

### Trace d'exécution (simulée) :
- a = 10
- b = 20
- Pile : [10, 20]
- Après ADD : [30]
- resultat = 30
- Affichage : 30

---

## Exemple 3 : Boucle While (exemple3.txt)

### Code Source :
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

### Output dans codeInterm.txt :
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

### Trace d'exécution (simulée) :
- n = 5, compteur = 0
- Itération 1 : compteur < 5 ? Oui → compteur = 1
- Itération 2 : compteur < 5 ? Oui → compteur = 2
- Itération 3 : compteur < 5 ? Oui → compteur = 3
- Itération 4 : compteur < 5 ? Oui → compteur = 4
- Itération 5 : compteur < 5 ? Oui → compteur = 5
- Itération 6 : compteur < 5 ? Non → Sortie de boucle
- Affichage : 5

---

## Exemple 4 : Multiplication et Priorité (exemple4.txt)

### Code Source :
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

### Output dans codeInterm.txt :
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

### Trace d'exécution (simulée) :
- x = 3, y = 4
- Calcul : x * y = 3 * 4 = 12
- Puis : 12 + 2 = 14
- z = 14
- Test : 14 > 10 ? Oui
- Affichage : 14

**Note :** La priorité des opérateurs est respectée (multiplication avant addition)

---

## Exemple 5 : Lecture et Maximum (exemple5.txt)

### Code Source :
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

### Output dans codeInterm.txt :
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

### Trace d'exécution (simulée) :
**Cas 1 : a=15, b=10**
- Lecture : a = 15, b = 10
- Comparaison : 15 > 10 ? Oui
- Affichage : 15

**Cas 2 : a=7, b=20**
- Lecture : a = 7, b = 20
- Comparaison : 7 > 20 ? Non
- Affichage : 20

---

## Exemples Additionnels à Tester

### Exemple 6 : Boucle Imbriquée

**Code :**
```pascal
program exemple6;
var i, j : integer;
begin
  i := 0;
  while i < 3 do i := i + 1;
  writeln(i);
end.
```

**Output attendu :**
```
PUSH 0
AFFECT i
WHILE_START:
LOAD i
PUSH 3
CMP_LT
BZ WHILE_END
LOAD i
PUSH 1
ADD
AFFECT i
BR WHILE_START
WHILE_END:
WRITELN i
```

---

### Exemple 7 : Multiple Conditions

**Code :**
```pascal
program exemple7;
var x, y, z : integer;
begin
  x := 5;
  y := 3;
  if x > y then z := x else z := y;
  writeln(z);
end.
```

**Output attendu :**
```
PUSH 5
AFFECT x
PUSH 3
AFFECT y
LOAD x
LOAD y
CMP_GT
BZ ELSE_LABEL
LOAD x
AFFECT z
BR END_IF
ELSE_LABEL:
LOAD y
AFFECT z
END_IF:
WRITELN z
```

---

### Exemple 8 : Expression Complexe

**Code :**
```pascal
program exemple8;
var a, b, c, resultat : integer;
begin
  a := 2;
  b := 3;
  c := 4;
  resultat := a + b * c;
  writeln(resultat);
end.
```

**Output attendu :**
```
PUSH 2
AFFECT a
PUSH 3
AFFECT b
PUSH 4
AFFECT c
LOAD a
LOAD b
LOAD c
MUL
ADD
AFFECT resultat
WRITELN resultat
```

**Résultat : 2 + (3 * 4) = 2 + 12 = 14**

---

## Comment Tester Vos Propres Programmes

1. **Créer un nouveau fichier** (ex: `montest.txt`)
2. **Écrire votre code Pascal**
3. **Compiler et exécuter :**
   ```bash
   .\analyseur_lexicale.exe montest.txt
   ```
4. **Vérifier codeInterm.txt** pour voir le code généré

---

## Différences avec le Projet cc.c

Le projet `cc.c` dans le dossier `Projet_compilation` est similaire mais :
- Utilise une syntaxe légèrement différente
- Lit depuis `codeSource.txt`
- Écrit dans `codeInterm.txt`
- Gère différemment les commentaires

Notre projet `analyseur lexicale.c` est plus complet et corrigé.

---

## Structure de la Pile d'Exécution (Conceptuel)

Pour comprendre le code intermédiaire :

```
Instruction      Pile avant    Opération    Pile après
---------------------------------------------------------
PUSH 5          []            Empiler 5    [5]
PUSH 3          [5]           Empiler 3    [5, 3]
ADD             [5, 3]        5+3          [8]
AFFECT x        [8]           x=8, dépiler []
LOAD x          []            Empiler x    [8]
```

---

**Date de création : 30 Novembre 2025**
**Projet : Analyseur Lexical et Syntaxique avec Génération de Code Intermédiaire**

