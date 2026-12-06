# Prediction de la consommation energetique d'un batiment (reseau de neurones en C)

Projet de Langage C - Bachelor Informatique B2 (ESGI) - Groupe : Mathys, James, Timéo.

Programme en C, **sans bibliotheque d'IA**, qui apprend à prédire la consommation
d'énergie (en kWh) d'un batiment à partir de 5 capteurs, grâce à un perceptron
multicouche (MLP) entrainé par retropropagation.

| Membre | Role |
|---|---|
| Mathys | Données : lecture et validation du CSV, mélange, séparation 80/20, normalisation |
| James | Reseau et apprentissage : structure, initialisation, propagation avant, rétropropagation, entrainement |
| Tim | Chef de projet : évaluation (RMSE, MAE, R2), fichiers de résultats, sauvegarde du modèle, prédiction au clavier, Makefile, documentation |

Depot : https://github.com/matpaaa/c_neural

## Le problème

L'entreprise fictive EcoSmart Building mesure la température interieure, la
température exterieure, l'humidité, la luminosité et la présence. La relation
entre ces capteurs et la consommation n'est pas linéaire : une régression
linéaire se trompe d'environ 41 kWh, ce qui motive l'usage d'un reseau de neurones.

## Architecture

Reseau **5 -> 8 -> 4 -> 1** (89 parametres : poids et biais).

- Couches cachées : activation ReLU (sigmoide disponible via l'enum `Activation`).
- Sortie : linéaire (regression).
- Poids initialisés par la méthode de He, biais des couches cachées a 0,1.
- Les poids sont stockés dans des matrices : `W1[5][8]`, `W2[8][4]`, `W3[4][1]`
  (matrices d'adjacence du graphe oriente pondéré).
- Erreur : MSE ; apprentissage : retropropagation, taux `ETA = 0.01`,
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

## Arboréscence

```
.
├── Makefile
├── README.md
├── CONTRIBUTIONS.md
├── include/        csv.h, reseau.h, apprentissage.h
├── src/            main.c, csv.c, reseau.c, apprentissage.c
├── data/           energie_batiment.csv
└── resultats/      fichiers générés par le programme
```

## Compilation

Prerequis : `gcc` et `make` (Linux, WSL ou macOS).

```bash
make          # compile avec -Wall -Wextra -std=c99 (-lm), sans avertissement
make clean    # supprime les fichiers compiles
```

## Execution

Lancer le programme **depuis la racine du projet** (les chemins `data/` et
`resultats/` sont relatifs) :

```bash
./energie
```

Le programme :

1. charge et prepare les données ;
2. entraine le reseau (affichage de la MSE toutes les 200 epoques) ;
3. évalue le modèle sur le jeu de test (RMSE, MAE, R2 en kWh) ;
4. écrit les fichiers de résultats ;
5. sauvegarde le modèle ;
6. propose une prédiction au clavier (cinq valeurs à saisir, une par ligne).

### Fichiers générés dans `résultats/`

| Fichier | Contenu |
|---|---|
| `erreurs_epoques.csv` | `epoque;mse_train;mse_test` pour chaque époque (valeurs normalisées) |
| `predictions_test.csv` | `reel;predit;ecart` en kWh sur les 104 lignes de test (`ecart = predit - reel`) |
| `poids_finaux.txt` | architecture, activation, hyperparametres, min/max de normalisation, poids et biais |

### Exemple de sortie

```
Résultat sous windows : 
520 mesures valides chargees : 416 apprentissage, 104 test
Epoque 0 : MSE train = 0.019056, MSE test = 0.015763
Epoque 200 : MSE train = 0.002707, MSE test = 0.001745
...
Epoque 1800 : MSE train = 0.000909, MSE test = 0.000568
=== Evaluation sur le jeu de test ===
RMSE : 12.25 kWh
MAE  : 8.55 kWh
R2   : 0.9812

=== Prediction de la consommation ===
Temperature interieure (degC) [18 ; 26] : 22
Temperature exterieure (degC) [-5 ; 40] : 14
Humidite (%) [20 ; 90] : 50
Luminosite (lux) [0 ; 1000] : 600
Presence (0 = vide, 1 = occupe) [0 ; 1] : 1
Consommation predite : 246.4 kWh
```
```
Résultat sous Linux
timeo@PCTimeo:/mnt/c/ESGI/Projet_C_Neural/c_neural$ ./energie
520 mesures valides chargees : 416 apprentissage, 104 test
Epoque 0 : MSE train = 0.019331, MSE test = 0.018873
Epoque 200 : MSE train = 0.001512, MSE test = 0.002560
...
Epoque 1800 : MSE train = 0.000652, MSE test = 0.001028
=== Evaluation sur le jeu de test ===
RMSE : 16.19 kWh
MAE  : 11.58 kWh
R2   : 0.9704

=== Prediction de la consommation ===
Temperature interieure (degC) [18 ; 26] : 15
Valeur invalide, recommencez.
Temperature interieure (degC) [18 ; 26] : 18
Temperature exterieure (degC) [-5 ; 40] : -5
Humidite (%) [20 ; 90] : 20
Luminosite (lux) [0 ; 1000] : 0
Presence (0 = vide, 1 = occupe) [0 ; 1] : 0
Consommation predite : 239.9 kWh
Autre prediction ? (o/n) : n
```

Resultat : RMSE < 15 kWh (objectif du sujet), contre environ 41 kWh pour la
regression lineaire de reference.

Remarque : les résultats dependent de la graine aléatoire (`GRAINE` dans
`src/main.c`) ; une autre graine donne un autre résultat, d'ou l'analyse sur
plusieurs graines dans le rapport.

## Vérification mémoire (Valgrind)

```bash
printf '22\n14\n50\n600\n1\nn\n' | valgrind --leak-check=full ./energie
```

Résultat : aucune fuite (`All heap blocks were freed -- no leaks are possible`,
`ERROR SUMMARY: 0 errors from 0 contexts`).

```
Valgrind : timeo@PCTimeo:/mnt/c/ESGI/Projet_C_Neural/c_neural$ printf '22\n14\n50\n600\n1\nn\n' | valgrind --leak-check=full ./energie
==2388== Memcheck, a memory error detector
==2388== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==2388== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==2388== Command: ./energie
==2388==
520 mesures valides chargees : 416 apprentissage, 104 test
Epoque 0 : MSE train = 0.019331, MSE test = 0.018873
Epoque 200 : MSE train = 0.001512, MSE test = 0.002560
...
Epoque 1800 : MSE train = 0.000652, MSE test = 0.001028
=== Evaluation sur le jeu de test ===
RMSE : 16.19 kWh
MAE  : 11.58 kWh
R2   : 0.9704

=== Prediction de la consommation ===
Temperature interieure (degC) [18 ; 26] : Temperature exterieure (degC) [-5 ; 40] : Humidite (%) [20 ; 90] : Luminosite (lux) [0 ; 1000] : Presence (0 = vide, 1 = occupe) [0 ; 1] : Consommation predite : 241.9 kWh
Autre prediction ? (o/n) : ==2388==
==2388== HEAP SUMMARY:
==2388==     in use at exit: 0 bytes in 0 blocks
==2388==   total heap usage: 15 allocs, 15 frees, 118,624 bytes allocated
==2388==
==2388== All heap blocks were freed -- no leaks are possible
==2388==
==2388== For lists of detected and suppressed errors, rerun with: -s
==2388== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

## Limites

- Données simulées : les performances réelles dépendraient de données terrain.
- Variables absentes (jour, heure, saison...) qui influencent la consommation.
- Le generateur `rand()` n'est pas identique entre systemes : les chiffres peuvent varier légèrement d'une plate-forme à l'autre.









