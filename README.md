# Projet C++ pour la Finance — ESILV 2026

Implémentation de trois méthodes de valorisation d'options :
formule fermée de Black-Scholes, arbre binomial (Cox-Ross-Rubinstein)
et Monte Carlo. Options vanilla, digitales, asiatiques et américaines.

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

### VS Code + Code Runner (macOS)
Le dépôt inclut un dossier `.vscode/` préconfiguré pour macOS afin de lancer les tests directement avec l'extension **Code Runner** (`formulahendry.code-runner`). 
*(Ce dossier est spécifique à cette configuration : si vous utilisez un autre OS ou préférez compiler à la main, ignorez-le et passez par le terminal ci-dessous.)*

1. Ouvrir le projet dans **VS Code** et installer l'extension **Code Runner**.
2. Ouvrir **un seul** fichier de test (`tests/test1.cpp`, `tests/test2.cpp` ou `tests/test3.cpp`).
3. Cliquer sur **Run Code** (`▶` en haut à droite, ou `Ctrl + Option + N`).

### En ligne de commande (macOS / Linux)
Depuis la racine du projet :

```bash
mkdir -p build
g++ -std=c++17 -Isrc src/*.cpp tests/main.cpp -o build/projet
./build/projet
```

Pour exécuter un test individuel, par exemple `tests/test1.cpp` :

```bash
g++ -std=c++17 -Isrc src/*.cpp tests/test1.cpp -o build/test1
./build/test1
```

## Rendu

Le zip ne contient que les `.h`/`.cpp` de `src/`, sans `main()`, moins de 1 Mo.
Il est nommé d'après le nom de famille du représentant de l'équipe.
