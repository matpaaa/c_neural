# Contributions

Depot : https://github.com/matpaaa/c_neural

Groupe = Mathys, James et Timéo - Projet de Langage C Bachelor 2 ESGI

Chaque membre a programmé sur sa propre branche Git (`feat/mathys`, `James`,
`TIM`) ; l'historique des commits fait foi
(`git log --author=<nom>`).

## Répartition des rôles

| Membre | Role | Fichiers principaux |
|---|---|---|
| **Mathys** | Données : acquisition et préparation | `src/csv.c`, `include/csv.h` |
| **James** | Réseau et apprentissage | `src/reseau.c`, `include/reseau.h`, `src/apprentissage.c`, `include/apprentissage.h` |
| **Tim** | Chef de projet : évaluation, résultats, sauvegarde, prediction, integration | `src/apprentissage.c` et `src/reseau.c` (parties ci-dessous), `src/main.c`, `Makefile` |

## Détail par membre

### Mathys - données (`csv.c`, `csv.h`)

- `read_data_file` : lecture du CSV avec allocation dynamique (`malloc`/`realloc`),
  vérification de `fopen` et de l'allocation.
- `parse_sample`, `read_line` : lecture et validation de chaque ligne
  (6 champs, plages de valeurs, Presence a 0 ou 1) ; les lignes invalides sont signalées.
- `shuffle_data` : mélange Fisher-Yates avec `srand(42)`.
- `normalize_data` : normalisation min-max, minimum et maximum calculés sur
  l'apprentissage uniquement.
- `prepare_data`, `free_dataset` : enchainement de la preparation (lecture,
  melange, separation 80/20, normalisation) et libération de la mémoire.
- Structures `Data`, `Normalization`, `Dataset`.

### James - réseau et apprentissage (`reseau.c`, `apprentissage.c`)

- Structure `Reseau` (matrices `W1`, `W2`, `W3`, biais, activations memorisées)
  et `enum Activation`.
- `initialiser_reseau` : initialisation des poids (methode de He) et des biais.
- `activer`, `derivee` : ReLU et sigmoide avec leurs derivées.
- `propagation_avant` : calcul de la sortie couche par couche (5 -> 8 -> 4 -> 1).
- `retropropagation` : calcul de tous les deltas avant la mise à jour des poids.
- `calculer_mse`, `melanger_epoque`, `entrainer` : apprentissage multi-epoques
  avec remélange à chaque epoque.

### Tim - évaluation, résultats, sauvegarde, prédiction (`apprentissage.c`, `reseau.c`, `main.c`)

- `ouvrir_fichier_erreurs`, `ecrire_erreur_epoque` : fichier `erreurs_epoques.csv`
  (`epoque;mse_train;mse_test`) ; ajout de la MSE de test dans `entrainer`.
- `normaliser_valeur`, `denormaliser_conso` : conversion entre valeurs normalisées
  et kWh.
- `evaluer`, `afficher_metriques` : RMSE, MAE et R2 en kWh sur le jeu de test.
- `ecrire_predictions` : fichier `predictions_test.csv` (`reel;predit;ecart`).
- `sauvegarder_modele`, `charger_modele` : fichier `poids_finaux.txt`
  (architecture, hyperparametres, normalisation, poids et biais) et rechargement.
- `predire_conso`, `predire_clavier` (et `lire_valeur`) : prédiction au clavier
  avec validation de la saisie.
- `main.c` : integration des parties de Mathys, James et Tim.

## Travail commun

- Choix de l'architecture 5 -> 8 -> 4 -> 1 et des hyperparametres.
- Fusion des branches et résolution des conflits (`constants.h` integré dans `csv.h`).
- Rédaction du rapport et préparation de la soutenance.