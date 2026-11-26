# Projet C++ pour la Finance — ESILV 2026

Implémentation de trois méthodes de valorisation d'options :
formule fermée de Black-Scholes, arbre binomial (Cox-Ross-Rubinstein)
et Monte Carlo. Options vanilla, digitales, asiatiques et américaines.

## Équipe

| Nom | Prénom | Parties traitées |
|-----|--------|------------------|
| ... | ...    | Partie I — Black-Scholes |
| ... | ...    | Partie II — CRR et digitales |
| ... | ...    | Partie III — Asiatiques et Monte Carlo |
| ... | ...    | Partie IV — Américaines |

## Structure du dépôt

- `src/` : code du projet, un `.h` et un `.cpp` par classe
  (`BinaryTree.h` seul, car c'est un template). C'est le contenu du zip de rendu.
- `tests/` : fichiers de test contenant des `main()`. Exclus du rendu.

## Architecture

```
Option (abstraite)
├── EuropeanVanillaOption (abstraite)
│   ├── CallOption
│   └── PutOption
├── EuropeanDigitalOption (abstraite)
│   ├── EuropeanDigitalCallOption
│   └── EuropeanDigitalPutOption
├── AsianOption (abstraite)
│   ├── AsianCallOption
│   └── AsianPutOption
└── AmericanOption (abstraite)
    ├── AmericanCallOption
    └── AmericanPutOption

Pricers : BlackScholesPricer, CRRPricer, BlackScholesMCPricer
Outils  : BinaryTree<T> (template), MT (singleton, std::mt19937)
```

## Compiler et tester

### Visual Studio 2022
1. Créer un projet « Console App » vide.
2. Ajouter tous les fichiers de `src/`, puis **un seul** fichier de `tests/`.
3. Compiler et exécuter (Ctrl+F5).

### En ligne de commande (Git Bash, Linux, macOS)
```bash
g++ -std=c++17 src/*.cpp tests/main.cpp -o projet
./projet
```

## Rendu

Le zip ne contient que les `.h`/`.cpp` de `src/`, sans `main()`, moins de 1 Mo.
Il est nommé d'après le nom de famille du représentant de l'équipe.
