# Prédiction de la consommation énergétique d'un bâtiment (réseau de neurones en C)

Projet de Langage C - Bachelor Informatique B2 (ESGI) - Groupe : Mathys, James, Timéo.

Programme en C, **sans bibliothèque d'IA**, qui apprend à prédire la consommation
d'énergie (en kWh) d'un bâtiment à partir de 5 capteurs, grâce à un perceptron
multicouche (MLP) entraîné par rétropropagation.

| Membre | Rôle |
|---|---|
| Mathys | Données : lecture et validation du CSV, mélange, séparation 80/20, normalisation |
| James | Réseau et apprentissage : structure, initialisation, propagation avant, rétropropagation, entraînement |
| Tim | Chef de projet : évaluation (RMSE, MAE, R2), fichiers de résultats, sauvegarde du modèle, prédiction au clavier, Makefile, documentation |

Dépôt : https://github.com/matpaaa/c_neural

## Le problème

L'entreprise fictive EcoSmart Building mesure la température intérieure, la
température extérieure, l'humidité, la luminosité et la présence. La relation
entre ces capteurs et la consommation n'est pas linéaire : une régression
linéaire se trompe d'environ 41 kWh, ce qui motive l'usage d'un réseau de neurones.

## Architecture

Réseau **5 -> 8 -> 4 -> 1** (89 paramètres : poids et biais).

- Couches cachées : activation ReLU (sigmoïde disponible via l'enum `Activation`).
- Sortie : linéaire (régression).
- Poids initialisés par la méthode de He réduite de moitié (`FACTEUR_INIT = 0.5`),
  biais des couches cachées à 0,5 (`BIAIS_CACHE`), biais de sortie à 0.
- Les poids sont stockés dans des matrices : `W1[5][8]`, `W2[8][4]`, `W3[4][1]`
  (matrices d'adjacence du graphe orienté pondéré).
- Erreur : MSE ; apprentissage : rétropropagation, pas `ETA = 0.1` décroissant
  linéairement jusqu'à 5 % de sa valeur (`DECROISSANCE = 0.95`),
  `NB_EPOQUES = 2000`, mélange du jeu d'apprentissage à chaque époque.

## Données

Fichier `data/energie_batiment.csv` : 520 mesures, 6 colonnes
`TempInt, TempExt, Humid, Luminosite, Presence, Conso`.

- Les lignes invalides (valeur hors plage, champ manquant, Présence autre que 0 ou 1)
  sont signalées et ignorées.
- Mélange avec `srand(42)`, puis séparation **80 % / 20 %** : 416 lignes
  d'apprentissage, 104 de test.
- Normalisation min-max de toutes les colonnes (Conso comprise) : le minimum et
  le maximum sont calculés **sur l'apprentissage uniquement**, puis appliqués au test.

## Arborescence

```
.
├── Makefile
├── README.md
├── CONTRIBUTIONS.md
├── seed.sh         test sur 10 graines
├── include/        csv.h, reseau.h, apprentissage.h
├── src/            main.c, csv.c, reseau.c, apprentissage.c
├── data/           energie_batiment.csv
└── resultats/      fichiers générés par le programme
```

## Compilation

Prérequis : `gcc` et `make` (Linux, WSL ou macOS).

```bash
make          # compile avec -Wall -Wextra -std=c99 (-lm), sans avertissement
make clean    # supprime les fichiers compilés
```

## Exécution

Lancer le programme **depuis la racine du projet**
```bash
./energie            # entraîne avec la graine par défaut (7)
./energie 12         # entraîne avec une autre graine
./energie --predire  # recharge resultats/poids_finaux.txt et prédit, sans réentraîner
```

Le programme (mode d'entraînement) :

1. charge et prépare les données ;
2. entraîne le réseau (affichage de la MSE toutes les 200 époques) ;
3. évalue le modèle sur le jeu de test (RMSE, MAE, R2 en kWh) ;
4. écrit les fichiers de résultats ;
5. sauvegarde le modèle ;
6. propose une prédiction au clavier (cinq valeurs à saisir, une par ligne).

Le script `seed.sh` lance l'entraînement sur les graines 1 à 10 et affiche
RMSE, MAE et R2 de chacune :

```bash
bash seed.sh
```

### Fichiers générés dans `resultats/`

| Fichier | Contenu |
|---|---|
| `erreurs_epoques.csv` | `epoque;mse_train;mse_test` pour chaque époque (valeurs normalisées) |
| `predictions_test.csv` | `reel;predit;ecart` en kWh sur les 104 lignes de test (`ecart = predit - reel`) |
| `poids_finaux.txt` | architecture, activation, hyperparamètres, min/max de normalisation, poids et biais |

### Exemple de sortie

#### Résultat sous Windows

```
PS C:\ESGI\Projet_C_Neural\c_neural> ./energie 7
520 mesures valides chargees : 416 apprentissage, 104 test
Epoque 0 : MSE train = 0.010554, MSE test = 0.010500
Epoque 200 : MSE train = 0.000641, MSE test = 0.000515
...
Epoque 1800 : MSE train = 0.000393, MSE test = 0.000407
=== Evaluation sur le jeu de test ===
RMSE : 10.37 kWh
MAE  : 7.47 kWh
R2   : 0.9865
=== Prediction de la consommation ===
Temperature interieure (degC) [18 ; 26] : 23
Temperature exterieure (degC) [-5 ; 40] : 32
Humidite (%) [20 ; 90] : 54
Luminosite (lux) [0 ; 1000] : 243
Presence (0 = vide, 1 = occupe) [0 ; 1] : 1
Consommation predite : 331.4 kWh
Autre prediction ? (o/n) : n
```

#### Résultat sous Linux

```
timeo@PCTimeo:/mnt/c/ESGI/Projet_C_Neural/c_neural$ ./energie 7
520 mesures valides chargees : 416 apprentissage, 104 test
Epoque 0 : MSE train = 0.008754, MSE test = 0.009274
Epoque 200 : MSE train = 0.000572, MSE test = 0.000706
...
Epoque 1800 : MSE train = 0.000387, MSE test = 0.000574
=== Evaluation sur le jeu de test ===
RMSE : 12.25 kWh
MAE  : 9.01 kWh
R2   : 0.9830
=== Prediction de la consommation ===
Temperature interieure (degC) [18 ; 26] : 24
Temperature exterieure (degC) [-5 ; 40] : 16
Humidite (%) [20 ; 90] : 43
Luminosite (lux) [0 ; 1000] : 478
Presence (0 = vide, 1 = occupe) [0 ; 1] : 1
Consommation predite : 219.7 kWh
```

Résultat : RMSE < 15 kWh (objectif du sujet), contre environ 41 kWh pour la
régression linéaire de référence.

Remarque : les résultats dépendent de la graine aléatoire (par défaut 7, ou
`./energie <graine>`). Sur 10 graines, la RMSE reste entre 10,5 et 12,8 kWh
(moyenne d'environ 11,6). Les résultats diffèrent aussi entre Windows et Linux
pour une même graine, car `rand()` n'est pas implémenté de la même façon :
d'où les deux exemples ci-dessus.

## Vérification mémoire (Valgrind)

```bash
printf '22\n14\n50\n600\n1\nn\n' | valgrind --leak-check=full ./energie
```

Résultat : aucune fuite (`All heap blocks were freed -- no leaks are possible`,
`ERROR SUMMARY: 0 errors from 0 contexts`).

```
Valgrind : timeo@PCTimeo:/mnt/c/ESGI/Projet_C_Neural/c_neural$ printf '22\n14\n50\n600\n1\nn\n' | valgrind --leak-check=full ./energie
==13565== Memcheck, a memory error detector
==13565== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==13565== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==13565== Command: ./energie
==13565==
520 mesures valides chargees : 416 apprentissage, 104 test
Epoque 0 : MSE train = 0.008754, MSE test = 0.009274
Epoque 200 : MSE train = 0.000572, MSE test = 0.000706
...
Epoque 1800 : MSE train = 0.000387, MSE test = 0.000574
=== Evaluation sur le jeu de test ===
RMSE : 12.25 kWh
MAE  : 9.01 kWh
R2   : 0.9830
=== Prediction de la consommation ===
Temperature interieure (degC) [18 ; 26] : Temperature exterieure (degC) [-5 ; 40] : Humidite (%) [20 ; 90] : Luminosite (lux) [0 ; 1000] : Presence (0 = vide, 1 = occupe) [0 ; 1] : Consommation predite : 243.4 kWh
Autre prediction ? (o/n) : ==13565==
==13565== HEAP SUMMARY:
==13565==     in use at exit: 0 bytes in 0 blocks
==13565==   total heap usage: 15 allocs, 15 frees, 118,624 bytes allocated
==13565==
==13565== All heap blocks were freed -- no leaks are possible
==13565==
==13565== For lists of detected and suppressed errors, rerun with: -s
==13565== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```