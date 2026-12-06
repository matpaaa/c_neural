/* Auteur : James - Role : propagation avant, retropropagation, MSE, entrainement */
#include <stdio.h>
#include <stdlib.h>
#include "../include/apprentissage.h"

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

    /* 1. Erreur sur la couche de sortie (activation lineaire) */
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

/* Auteur : Tim
   Ouvre le fichier d'historique des erreurs et ecrit l'en-tete.
   chemin : fichier a creer, par exemple "resultats/erreurs_epoques.csv".
   Retour : le fichier ouvert (a fermer avec fclose), ou NULL en cas d'erreur. */
FILE *ouvrir_fichier_erreurs(const char *chemin) {
    FILE *f = fopen(chemin, "w");
    if (f == NULL) {
        perror(chemin);
        return NULL;
    }
    fprintf(f, "epoque;mse_train;mse_test\n");
    return f;
}

/* Auteur : Tim
   Ecrit une ligne epoque;mse_train;mse_test (valeurs normalisees).
   Ne fait rien si f vaut NULL. */
void ecrire_erreur_epoque(FILE *f, int epoque, double mse_train, double mse_test) {
    if (f != NULL) {
        fprintf(f, "%d;%.8f;%.8f\n", epoque, mse_train, mse_test);
    }
}

/* Entrainement multi-epoques avec remelange a chaque epoque */
void entrainer(Reseau *r, Data *train, int n_train, Data *test, int n_test, FILE *f_res) {
    int epoque, k;
    double mse;

    for (epoque = 0; epoque < NB_EPOQUES; epoque++) {
        melanger_epoque(train, n_train);

        for (k = 0; k < n_train; k++) {
            propagation_avant(r, train[k].value);
            retropropagation(r, train[k].value, train[k].result, ETA);
        }

        mse = calculer_mse(r, train, n_train);
        double mse_test = calculer_mse(r, test, n_test);
        ecrire_erreur_epoque(f_res, epoque, mse, mse_test);
        if (epoque % 200 == 0) printf("Epoque %d : MSE = %f\n", epoque, mse);
    }
}