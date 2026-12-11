# 🚗 CrashTech — Road Data Analysis in C

**CrashTech** est une application en ligne de commande développée en C permettant d'analyser les données nationales d'accidents corporels de la circulation routière (base BAAC, 2005–2024) à partir de fichiers CSV volumineux.

## 📋 Fonctionnalités

Le programme propose **3 modes d'analyse**, chacun reposant sur une structure de données choisie selon la nature des requêtes :

1. **📊 Statistiques annuelles (`YEAR_DATA`)**
   - Bilan complet par année entre `2005` et `2024` : nombre d'accidents recensés, personnes tuées, blessés graves, blessés légers et indemnes.
   - Accès direct en **$\mathcal{O}(1)$** via un tableau indexé par année.

2. **📈 Pyramide des âges interactive (`AGE_DATA`)**
   - Distribution démographique des victimes par tranche d'âge (écart configurable de `1` à `20` ans).
   - Filtres dynamiques combinables : **Sexe** (Hommes / Femmes) et **Catégorie d'usager** (Conducteur, Passager, Piéton).
   - Stockage ordonné par **liste chaînée triée**.

3. **🔍 Recherche d'accident par identifiant (`CRASH_DATA`)**
   - Consultation détaillée d'un accident précis à partir de son année et de son identifiant unique (`collisionID`).
   - Affichage hiérarchique des véhicules impliqués (motif du trajet) et de chaque victime (âge, sexe, gravité, type d'usager).
   - Indexation par **arbre binaire de recherche équilibré (AVL)**.



## 🗂️ Architecture du projet

```text
crash-road-data-analysis/
├── include/
│   ├── AGE_DATA.h          # Structures et fonctions de la pyramide des âges
│   ├── CRASH_DATA.h        # Structures Crash, Vehicle, Victim et AVL
│   ├── YEAR_DATA.h         # Structure YearStats et statistiques annuelles
│   ├── constant.h          # Constantes et énumérations globales
│   ├── display.h           # Couleurs et en-tête terminal
│   ├── mode.h              # Énumération des modes d'exécution
│   └── utils.h             # Fonctions utilitaires
├── src/
│   ├── AGE_DATA.c          # Parsing CSV et gestion de la liste chaînée
│   ├── AVL.c               # Équilibrage AVL, recherche et libération mémoire
│   ├── CRASH_DATA.c        # Construction de l'AVL et insertion véhicules/victimes
│   ├── YEAR_DATA.c         # Calcul des statistiques annuelles
│   ├── display.c           # Nettoyage d'écran et affichage de la bannière
│   ├── displayYearData.c   # Affichage des statistiques annuelles
│   ├── displayAgeData.c    # Affichage de la pyramide des âges
│   ├── displayCrashData.c  # Affichage détaillé d'un accident
│   ├── input.c             # Lecture et validation sécurisée des entrées utilisateur
│   ├── menu.c              # Boucles de navigation des menus
│   └── utils.c             # Calcul d'âge, concaténation d'ID et utilitaires
├── main.c                  # Point d'entrée et routage des modes
├── Makefile                # Automatisation de la compilation
├── data.csv                # Fichier de donneés traité
├── rapport.pdf             # Rapport du projet
└── README.md
```



## ⚙️ Compilation et installation

### Prérequis
- Compilateur **GCC**
- Utilitaire **Make**
- Terminal (Linux, macOS ou WSL)

### Compiler le projet
```bash
git clone https://github.com/kilian-gthb/crash-road-data-analysis.git
cd crash-road-data-analysis
make
```

Nettoyer les fichiers objets et l'exécutable :
```bash
make clean    # Supprime le dossier build/ (et d'éventuels fichiers .o)
make fclean   # Supprime les fichiers .o et l'exécutable CrashTech
make re       # Recompile intégralement le projet
```



## 🚀 Utilisation

Exécute le programme en précisant le **mode d'analyse** et le **chemin vers le fichier CSV** :

```bash
./CrashTech <MODE> data.csv
```

### Exemples d'exécution
```bash
# 1. Statistiques par année
./CrashTech YEAR_DATA data.csv

# 2. Pyramide des âges interactive
./CrashTech AGE_DATA data.csv

# 3. Recherche rapide d'un accident dans l'arbre AVL
./CrashTech CRASH_DATA data.csv
```




## 👤 Auteurs

- [kilian-gthb](https://github.com/kilian-gthb)
- [Aoilian](https://github.com/Aoilian)
- [theophile123](https://github.com/theophile123)

---
*Projet réalisé dans le cadre du module Informatique3 à CyTech - 2026.*
