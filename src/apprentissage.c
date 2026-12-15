/* apprentissage.c - Entrainement, evaluation et prediction du reseau

 James : calculer_mse, propagation_avant, retropropagation, melanger_epoque,
         entrainer
 Tim   : ouvrir_fichier_erreurs, ecrire_erreur_epoque, normaliser_valeur,
         denormaliser_conso, evaluer, afficher_metriques, ecrire_predictions,
         saisie clavier (lire_valeur), predire_conso, predire_clavier
*/

#include <stdio.h>
#include <stdlib.h> 
#include <math.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>
#include "../include/apprentissage.h"

#define LONGUEUR_SAISIE 64  /* taille du tampon de saisie clavier */

/* MSE en valeurs normalisees : moyenne de (sortie - cible)^2 */
double calculer_mse(Reseau *r, Data *data, int n) {
    int k;
    double somme = 0.0, erreur;

    if (n <= 0) return 0.0;
    for (k = 0; k < n; k++) {
        propagation_avant(r, data[k].value);
        erreur = r->out[0] - data[k].result;
        somme += erreur * erreur;
    }
    return somme / n;
}

/* Propagation avant : calcule h1, h2 et out a partir des entrees (5 valeurs normalisees) */
void propagation_avant(Reseau *r, double *entrees) {
    int i, j;

    /* Entree (5) -> Cachee 1 (8) */
    for (j = 0; j < N_H1; j++) {
        r->h1[j] = r->b1[j];
        for (i = 0; i < N_IN; i++) {
            r->h1[j] += entrees[i] * r->W1[i][j];
        }
        r->h1[j] = activer(r->act, r->h1[j]);
    }

    /* Cachee 1 (8) -> Cachee 2 (4) */
    for (j = 0; j < N_H2; j++) {
        r->h2[j] = r->b2[j];
        for (i = 0; i < N_H1; i++) {
            r->h2[j] += r->h1[i] * r->W2[i][j];
        }
        r->h2[j] = activer(r->act, r->h2[j]);
    }

    /* Cachee 2 (4) -> Sortie (1), activation lineaire */
    for (j = 0; j < N_OUT; j++) {
        r->out[j] = r->b3[j];
        for (i = 0; i < N_H2; i++) {
            r->out[j] += r->h2[i] * r->W3[i][j];
        }
    }
}

/* Retropropagation : tous les deltas sont calcules avant de modifier les poids */
void retropropagation(Reseau *r, double *entrees, double cible, double eta) {
    int i, j;
    double d3[N_OUT];
    double d2[N_H2];
    double d1[N_H1];

    /* 1. Erreur sur la couche de sortie (activation lineaire)
    derivee de la MSE : (sortie - cible), le facteur 2 est absorbe par eta */
    for (j = 0; j < N_OUT; j++) {
        d3[j] = r->out[j] - cible;
    }

    /* 2. Erreur sur la couche cachee 2 (4 neurones) */
    for (j = 0; j < N_H2; j++) {
        double somme = 0.0;
        for (i = 0; i < N_OUT; i++) {
            somme += d3[i] * r->W3[j][i];
        }
        d2[j] = somme * derivee(r->act, r->h2[j]);
    }

    /* 3. Erreur sur la couche cachee 1 (8 neurones) */
    for (j = 0; j < N_H1; j++) {
        double somme = 0.0;
        for (i = 0; i < N_H2; i++) {
            somme += d2[i] * r->W2[j][i];
        }
        d1[j] = somme * derivee(r->act, r->h1[j]);
    }

    /* 4. Mise a jour Cachee 2 -> Sortie */
    for (i = 0; i < N_H2; i++) {
        for (j = 0; j < N_OUT; j++) {
            r->W3[i][j] -= eta * r->h2[i] * d3[j];
        }
    }
    for (j = 0; j < N_OUT; j++) r->b3[j] -= eta * d3[j];

    /* 5. Mise a jour Cachee 1 -> Cachee 2 */
    for (i = 0; i < N_H1; i++) {
        for (j = 0; j < N_H2; j++) {
            r->W2[i][j] -= eta * r->h1[i] * d2[j];
        }
    }
    for (j = 0; j < N_H2; j++) r->b2[j] -= eta * d2[j];

    /* 6. Mise a jour Entree -> Cachee 1 */
    for (i = 0; i < N_IN; i++) {
        for (j = 0; j < N_H1; j++) {
            r->W1[i][j] -= eta * entrees[i] * d1[j];
        }
    }
    for (j = 0; j < N_H1; j++) r->b1[j] -= eta * d1[j];
}

/* Melange Fisher-Yates du train, appele a chaque epoque.
   Pas de srand ici : l'ordre change a chaque epoque. */
static void melanger_epoque(Data *d, int n) {
    int i, j;
    Data tmp;
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = d[i]; d[i] = d[j]; d[j] = tmp;
    }
}

FILE *ouvrir_fichier_erreurs(const char *chemin) {
    FILE *f = fopen(chemin, "w");
    if (f == NULL) {
        perror(chemin);
        return NULL;
    }
    fprintf(f, "epoque;mse_train;mse_test\n");
    return f;
}

void ecrire_erreur_epoque(FILE *f, int epoque, double mse_train, double mse_test) {
    if (f != NULL) {
        fprintf(f, "%d;%.8f;%.8f\n", epoque, mse_train, mse_test);
    }
}

/* Entrainement multi-epoques avec remelange a chaque epoque */
void entrainer(Reseau *r, Data *train, int n_train, Data *test, int n_test, FILE *f_res) {
    int epoque, k;
    double mse, eta;

    for (epoque = 0; epoque < NB_EPOQUES; epoque++) {
        /* pas decroissant : ETA a l'epoque 0, 5 % de ETA a la derniere */
        eta = ETA * (1.0 - DECROISSANCE * (double)epoque / NB_EPOQUES);
        melanger_epoque(train, n_train);

        for (k = 0; k < n_train; k++) {
            propagation_avant(r, train[k].value);
            retropropagation(r, train[k].value, train[k].result, eta);
        }

        mse = calculer_mse(r, train, n_train);
        double mse_test = calculer_mse(r, test, n_test);    /* suivi uniquement, sans mise a jour des poids */
        ecrire_erreur_epoque(f_res, epoque, mse, mse_test);
        if (epoque % 200 == 0) printf("Epoque %d : MSE train = %f, MSE test = %f\n", epoque, mse, mse_test);
    }
}

/* Normalise une valeur brute (meme formule que normalize_data dans csv.c).
   colonne : 0..4 = entrees, NB_DATA_ENTRIES = Conso. */
double normaliser_valeur(double valeur, int colonne, const Normalization *norm) {
    double etendue = norm->max[colonne] - norm->min[colonne];
    return etendue == 0 ? 0.0 : (valeur - norm->min[colonne]) / etendue;
}

/* Denormalise la sortie du reseau en kWh. */
double denormaliser_conso(double valeur_norm, const Normalization *norm) {
    return valeur_norm * (norm->max[NB_DATA_ENTRIES] - norm->min[NB_DATA_ENTRIES]) + norm->min[NB_DATA_ENTRIES];
}

/* Evaluation sur le jeu de test.
   r : reseau entraine, test : tableau de n echantillons normalises,
   norm : normalisation de l'apprentissage.
   Retour : RMSE, MAE (kWh) et R2 = 1 - SS_res / SS_tot. */
Metriques evaluer(Reseau *r, Data *test, int n, const Normalization *norm) {
    Metriques m = {0.0, 0.0, 0.0};
    double somme_carres = 0.0, somme_abs = 0.0, somme_reel = 0.0;
    double ss_tot = 0.0, moyenne, reel, predit, ecart;
    int k;

    if (n <= 0) return m;

    for (k = 0; k < n; k++) {
        propagation_avant(r, test[k].value);
        predit = denormaliser_conso(r->out[0], norm);
        reel = denormaliser_conso(test[k].result, norm);
        ecart = predit - reel;
        somme_carres += ecart * ecart;
        somme_abs += fabs(ecart);
        somme_reel += reel;
    }

    /* Deuxieme passage : variance totale des valeurs reelles (pour R2) */
    moyenne = somme_reel / n;
    for (k = 0; k < n; k++) {
        reel = denormaliser_conso(test[k].result, norm);
        ss_tot += (reel - moyenne) * (reel - moyenne);
    }

    m.rmse = sqrt(somme_carres / n);
    m.mae = somme_abs / n;
    m.r2 = ss_tot > 0.0 ? 1.0 - somme_carres / ss_tot : 0.0;
    return m;
}

void afficher_metriques(const Metriques *m) {
    printf("=== Evaluation sur le jeu de test ===\n");
    printf("RMSE : %.2f kWh\n", m->rmse);
    printf("MAE  : %.2f kWh\n", m->mae);
    printf("R2   : %.4f\n", m->r2);
}

/* Ecrit reel;predit;ecart pour chaque ligne de test.
   Retour : 0 si OK, -1 si erreur d'ouverture ou d'ecriture. */
int ecrire_predictions(const char *chemin, Reseau *r, Data *test, int n,
                       const Normalization *norm) {
    FILE *f = fopen(chemin, "w");
    double reel, predit;
    int k;

    if (f == NULL) {
        perror(chemin);
        return -1;
    }

    fprintf(f, "reel;predit;ecart\n");
    for (k = 0; k < n; k++) {
        propagation_avant(r, test[k].value);
        predit = denormaliser_conso(r->out[0], norm);
        reel = denormaliser_conso(test[k].result, norm);
        fprintf(f, "%.2f;%.2f;%.2f\n", reel, predit, predit - reel);
    }

    if (ferror(f)) {
        fprintf(stderr, "%s : erreur d'ecriture\n", chemin);
        fclose(f);
        return -1;
    }
    if (fclose(f) != 0) {
        fprintf(stderr, "%s : erreur a la fermeture\n", chemin);
        return -1;
    }
    return 0;
}

static const char *INVITES[NB_DATA_ENTRIES] = {
    "Temperature interieure (degC)",
    "Temperature exterieure (degC)",
    "Humidite (%)",
    "Luminosite (lux)",
    "Presence (0 = vide, 1 = occupe)"
};

/* Lit une valeur reelle dans [min ; max] (si binaire : 0 ou 1 uniquement).
   Redemande tant que la saisie est invalide.
   Retourne 0 si OK, -1 en fin de fichier. */
static int lire_valeur(const char *invite, double min, double max,
                       int binaire, double *valeur) {
    char saisie[LONGUEUR_SAISIE];
    char *fin, *p;
    size_t longueur;
    int trop_long, c;
    double v;

    for (;;) {
        printf("%s [%g ; %g] : ", invite, min, max);
        if (fgets(saisie, sizeof saisie, stdin) == NULL) return -1;

        longueur = strlen(saisie);
        trop_long = (longueur == sizeof saisie - 1 && saisie[longueur - 1] != '\n');
        if (trop_long) {
            /* vide le reste de la ligne pour ne pas polluer la saisie suivante */
            while ((c = getchar()) != EOF && c != '\n') { }
        }

        for (p = saisie; *p != '\0'; p++) {
            if (*p == ',') *p = '.';   /* accepte la virgule decimale */
        }

        errno = 0;
        v = strtod(saisie, &fin);
        if (!trop_long && fin != saisie) {
            while (isspace((unsigned char)*fin)) fin++;
            if (*fin == '\0' && errno != ERANGE && isfinite(v) &&
                v >= min && v <= max && (!binaire || v == 0 || v == 1)) {
                *valeur = v;
                return 0;
            }
        }
        printf("Valeur invalide, recommencez.\n");
    }
}

/* Prediction en kWh pour 5 valeurs brutes. */
double predire_conso(Reseau *r, const double brut[NB_DATA_ENTRIES], const Normalization *norm) {
    double x[NB_DATA_ENTRIES];
    int i;

    for (i = 0; i < NB_DATA_ENTRIES; i++) {
        x[i] = normaliser_valeur(brut[i], i, norm);
    }
    propagation_avant(r, x);
    return denormaliser_conso(r->out[0], norm);
}

/* Dialogue de prediction au clavier. */
int predire_clavier(Reseau *r, const Normalization *norm) {
    static const double minimum[] = CSV_MIN_VALUES;
    static const double maximum[] = CSV_MAX_VALUES;
    char reponse[LONGUEUR_SAISIE];
    double brut[NB_DATA_ENTRIES];
    int i;

    do {
        printf("\n=== Prediction de la consommation ===\n");
        for (i = 0; i < NB_DATA_ENTRIES; i++) {
            if (lire_valeur(INVITES[i], minimum[i], maximum[i],
                            i == CSV_PRESENCE_COLUMN, &brut[i]) != 0) {
                return -1;
            }
        }
        printf("Consommation predite : %.1f kWh\n", predire_conso(r, brut, norm));
        printf("Autre prediction ? (o/n) : ");
        if (fgets(reponse, sizeof reponse, stdin) == NULL) break;
    } while (reponse[0] == 'o' || reponse[0] == 'O');

    return 0;
}