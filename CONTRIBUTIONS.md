# Contributions

Dépôt : https://github.com/matpaaa/c_neural

Groupe = Mathys, James et Timéo - Projet de Langage C Bachelor 2 ESGI

Chaque membre a programmé sur sa propre branche Git (`feat/mathys`, `James`,
`TIM`) ; l'historique des commits fait foi
(`git log --author=<nom>`). Chaque fichier source commence par un en-tête
indiquant l'auteur de chaque fonction.

## Répartition des rôles

| Membre | Rôle | Fichiers principaux |
|---|---|---|
| **Mathys** | Données : acquisition et préparation | `src/csv.c`, `include/csv.h` |
| **James** | Réseau et apprentissage | `src/reseau.c`, `include/reseau.h`, `src/apprentissage.c`, `include/apprentissage.h` |
| **Tim** | Chef de projet : évaluation, résultats, sauvegarde, prédiction, intégration | `src/apprentissage.c`, `include/apprentissage.h`, `include/reseau.h`, `src/reseau.c`, `src/main.c`, `Makefile`, `seed.sh` |

## Détail par membre

### Mathys - données (`csv.c`, `csv.h`)

- `read_data_file` : lecture du CSV avec allocation dynamique (`malloc`/`realloc`),
  vérification de `fopen` et de l'allocation.
- `parse_sample`, `read_line` : lecture et validation de chaque ligne
  (6 champs, plages de valeurs, Presence à 0 ou 1) ; les lignes invalides sont signalées.
- `shuffle_data` : mélange Fisher-Yates avec `srand(42)`.
- `normalize_data` : normalisation min-max, minimum et maximum calculés sur
  l'apprentissage uniquement.
- `prepare_data`, `free_dataset` : enchaînement de la préparation (lecture,
  mélange, séparation 80/20, normalisation) et libération de la mémoire.
- Structures `Data`, `Normalization`, `Dataset`.

### James - réseau et apprentissage (`reseau.c`, `apprentissage.c`)

- Structure `Reseau` (matrices `W1`, `W2`, `W3`, biais, activations mémorisées)
  et `enum Activation`.
- `initialiser_reseau` : initialisation des poids (méthode de He) et des biais.
- `activer`, `derivee` : ReLU et sigmoïde avec leurs dérivées.
- `propagation_avant` : calcul de la sortie couche par couche (5 -> 8 -> 4 -> 1).
- `retropropagation` : calcul de tous les deltas avant la mise à jour des poids.
- `calculer_mse`, `melanger_epoque`, `entrainer` : apprentissage multi-époques
  avec remélange à chaque époque.

### Tim - évaluation, résultats, sauvegarde, prédiction (`apprentissage.c`, `include/apprentissage.h`, `include/reseau.h`, `reseau.c`, `main.c`)

- `ouvrir_fichier_erreurs`, `ecrire_erreur_epoque` : fichier `erreurs_epoques.csv`
  (`epoque;mse_train;mse_test`) ; ajout de la MSE de test dans `entrainer`.
- `normaliser_valeur`, `denormaliser_conso` : conversion entre valeurs normalisées
  et kWh.
- `evaluer`, `afficher_metriques` : RMSE, MAE et R2 en kWh sur le jeu de test.
- `ecrire_predictions` : fichier `predictions_test.csv` (`reel;predit;ecart`).
- `sauvegarder_modele`, `charger_modele` : fichier `poids_finaux.txt`
  (architecture, hyperparamètres, normalisation, poids et biais) et rechargement.
- `predire_conso`, `predire_clavier` (et `lire_valeur`) : prédiction au clavier
  avec validation de la saisie.
- `main.c` : intégration des parties de Mathys, James et Tim ; lecture des
  arguments (`lire_graine`, mode `--predire`).
- `Makefile`, `seed.sh` (test sur 10 graines), README et CONTRIBUTIONS.

## Travail commun

- Choix de l'architecture 5 -> 8 -> 4 -> 1 et des hyperparamètres.
- Stabilisation de l'entraînement : pas décroissant, initialisation réduite,
  biais des couches cachées à 0,5 (RMSE entre 10,5 et 12,8 kWh sur 10 graines).
- Fusion des branches et résolution des conflits (`constants.h` intégré dans `csv.h`).
- Rédaction du rapport et préparation de la soutenance.