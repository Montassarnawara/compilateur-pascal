# 🚀 GUIDE DE COMPILATION ET TEST

## 📍 ÉTAPE 1 : Aller dans le dossier du projet

```powershell
cd "C:\Users\lapte\OneDrive - ensi-uma.tn\Bureau\comb\mini projet"
```

---

## ⚙️ ÉTAPE 2 : Compiler le code

### Commande de compilation :
```powershell
g++ version_finale.cpp -o version_finale.exe
```

### Que fait cette commande ?
- `g++` : Le compilateur C++
- `version_finale.cpp` : Votre fichier source
- `-o version_finale.exe` : Crée l'exécutable nommé `version_finale.exe`

### Résultat attendu :
Si la compilation réussit, vous ne verrez **aucun message d'erreur** et le fichier `version_finale.exe` sera créé.

---

## 🧪 ÉTAPE 3 : Tester le code

### Commande de test :
```powershell
.\version_finale.exe fichier.txt
```

### Que fait cette commande ?
- `.\version_finale.exe` : Exécute votre programme
- `fichier.txt` : Le fichier de code source Pascal à analyser

### Sortie du programme :
1. **Messages de debug** : Affichent les tokens reconnus
2. **Code intermédiaire** : Généré dans le fichier `codeInterm.txt`
3. **Table des identificateurs** : Liste des variables avec leurs types

---

## 📝 ÉTAPE 4 : Voir le code intermédiaire généré

```powershell
Get-Content codeInterm.txt
```

Ou simplement :
```powershell
cat codeInterm.txt
```

---

## 🎯 EXEMPLES DE TESTS

### Test 1 : Fichier simple (exemple.txt)
Créez un fichier `exemple.txt` :
```pascal
program test; var x : integer;
begin x := 5; write(x); end.
```

Testez-le :
```powershell
.\version_finale.exe exemple.txt
```

---

### Test 2 : Boucle WHILE (exemple_while.txt)
```pascal
program boucle; var i : integer;
begin i := 0; while i < 5 do i := i + 1; end.
```

Testez-le :
```powershell
.\version_finale.exe exemple_while.txt
```

---

### Test 3 : Condition IF-ELSE
Utilisez le fichier existant :
```powershell
.\version_finale.exe fichier.txt
```

---

## ⚠️ TESTS D'ERREURS

### Erreur de type :
Créez `erreur_type.txt` :
```pascal
program test; var x : integer; y : char;
begin x := y; end.
```

```powershell
.\version_finale.exe erreur_type.txt
```

**Résultat attendu** : `ERREUR SEMANTIQUE: Affectation de type incompatible.`

---

### Variable non déclarée :
Créez `erreur_var.txt` :
```pascal
program test; var x : integer;
begin y := 5; end.
```

```powershell
.\version_finale.exe erreur_var.txt
```

**Résultat attendu** : `ERREUR SEMANTIQUE: Utilisation d'un identificateur non declare.`

---

## 🔧 COMMANDES RAPIDES

### Recompiler et tester en une ligne :
```powershell
g++ version_finale.cpp -o version_finale.exe ; .\version_finale.exe fichier.txt
```

### Tester plusieurs fichiers :
```powershell
.\version_finale.exe fichier.txt ; .\version_finale.exe exemple.txt
```

### Voir le résultat directement :
```powershell
.\version_finale.exe fichier.txt ; cat codeInterm.txt
```

---

## 📊 COMPRENDRE LA SORTIE

### Code intermédiaire (codeInterm.txt) :

| Instruction | Signification |
|-------------|---------------|
| `LOADI 5` | Charger la valeur immédiate 5 |
| `LOAD x` | Charger la valeur de la variable x |
| `AFFECT x` | Affecter une valeur à x |
| `ADD` | Addition |
| `SUB` | Soustraction |
| `MUL` | Multiplication |
| `DIV` | Division |
| `BZ LABEL` | Saut si zéro (Branch if Zero) |
| `BR LABEL` | Saut inconditionnel (Branch) |
| `WHILE_START_0:` | Début d'une boucle while |
| `WHILE_END_0:` | Fin d'une boucle while |
| `WRITELN x` | Afficher x avec retour à la ligne |

---

## ❓ PROBLÈMES COURANTS

### ❌ "g++ n'est pas reconnu..."
**Solution** : MinGW n'est pas installé ou pas dans le PATH
```powershell
C:\MinGW\bin\g++ version_finale.cpp -o version_finale.exe
```

### ❌ "Impossible d'ouvrir le fichier..."
**Solution** : Vérifiez que le fichier de test existe
```powershell
ls *.txt  # Liste tous les fichiers .txt
```

### ❌ Erreurs de syntaxe dans le fichier Pascal
**Solution** : Vérifiez que votre code suit la syntaxe :
- `program nom;` au début
- `var x : type;` pour les déclarations
- `begin ... end.` pour le corps du programme
- `;` après chaque instruction

---

## 📚 RÉSUMÉ EN 3 ÉTAPES

1. **Compiler** : `g++ version_finale.cpp -o version_finale.exe`
2. **Tester** : `.\version_finale.exe fichier.txt`
3. **Voir résultat** : `cat codeInterm.txt`

---

✅ **Votre compilateur est maintenant prêt à l'emploi !**
