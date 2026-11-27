#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "csv.h"
#include "reseau.h"
#include "apprentissage.h"

#define NB_EPOQUES 2000
#define ETA 0.01

/* Calcule min/max de chaque entree et de la sortie (a appeler sur le jeu d'apprentissage uniquement) */
void calculer_min_max(Echantillon *d, int n, double *min_x, double *max_x,
                      double *min_y, double *max_y) {
    int i, j;
    for (j = 0; j < N_IN; j++) {
        min_x[j] = d[0].x[j];
        max_x[j] = d[0].x[j];
    }
    *min_y = d[0].y;
    *max_y = d[0].y;

    for (i = 0; i < n; i++) {
        for (j = 0; j < N_IN; j++) {
            if (d[i].x[j] < min_x[j]) min_x[j] = d[i].x[j];
            if (d[i].x[j] > max_x[j]) max_x[j] = d[i].x[j];
        }
        if (d[i].y < *min_y) *min_y = d[i].y;
        if (d[i].y > *max_y) *max_y = d[i].y;
    }
}

/* Applique la normalisation min-max avec des min/max deja calcules */
void appliquer_normalisation(Echantillon *d, int n, double *min_x, double *max_x,
                             double min_y, double max_y) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < N_IN; j++) {
            d[i].x[j] = (d[i].x[j] - min_x[j]) / (max_x[j] - min_x[j]);
        }
        d[i].y = (d[i].y - min_y) / (max_y - min_y);
    }
}

void melanger(Echantillon *d, int n) {
    int i, j;
    Echantillon tmp;
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = d[i]; d[i] = d[j]; d[j] = tmp;
    }
}

/* Sauvegarde des matrices de poids finaux */
void sauvegarder_poids_finaux(Reseau *r, FILE *f) {
    int i, j;
    fprintf(f, "\n--- POIDS FINAUX ---\n");
    fprintf(f, "W1 (Entree -> Cachee 1) :\n");
    for (i = 0; i < N_IN; i++) {
        for (j = 0; j < N_H1; j++) fprintf(f, "%.4f ", r->W1[i][j]);
        fprintf(f, "\n");
    }
    fprintf(f, "\nW2 (Cachee 1 -> Cachee 2) :\n");
    for (i = 0; i < N_H1; i++) {
        for (j = 0; j < N_H2; j++) fprintf(f, "%.4f ", r->W2[i][j]);
        fprintf(f, "\n");
    }
    fprintf(f, "\nW3 (Cachee 2 -> Sortie) :\n");
    for (i = 0; i < N_H2; i++) {
        for (j = 0; j < N_OUT; j++) fprintf(f, "%.4f ", r->W3[i][j]);
        fprintf(f, "\n");
    }
}

int main(void) {
    Echantillon data[600];
    Reseau r;
    double min_y, max_y;
    double min_x[N_IN], max_x[N_IN];
    int nb_lignes = lire_csv("energie_batiment.csv", data, 600);

    if (nb_lignes > 0) {
        /* 1. Melange puis separation 80 % / 20 % */
        srand(42);
        melanger(data, nb_lignes);

        int n_train = (int)(nb_lignes * 0.8);
        int n_test = nb_lignes - n_train;
        Echantillon *train = data;
        Echantillon *test = data + n_train;

        /* 2. Normalisation : min/max calcules sur le train uniquement */
        calculer_min_max(train, n_train, min_x, max_x, &min_y, &max_y);
        appliquer_normalisation(train, n_train, min_x, max_x, min_y, max_y);
        appliquer_normalisation(test, n_test, min_x, max_x, min_y, max_y);

        /* 3. Reseau */
        initialiser_reseau(&r, ACT_RELU); /* ou ACT_SIGMOIDE */
        printf("Apprentissage sur %d lignes (test : %d lignes)...\n", n_train, n_test);

        FILE *f_res = fopen("resultats.txt", "w");
        if (f_res) fprintf(f_res, "Historique MSE par epoque :\n");

        /* 4. Entrainement */
        for (int epoque = 0; epoque < NB_EPOQUES; epoque++) {
            melanger(train, n_train);

            for (int k = 0; k < n_train; k++) {
                propagation_avant(&r, train[k].x);
                retropropagation(&r, train[k].x, train[k].y, ETA);
            }

            double mse_train = calculer_mse(&r, train, n_train);

            if (f_res) fprintf(f_res, "Epoque %d ; %f\n", epoque, mse_train);
            if (epoque % 200 == 0) printf("Epoque %d : MSE = %f\n", epoque, mse_train);
        }

        if (f_res) {
            sauvegarder_poids_finaux(&r, f_res);
            fclose(f_res);
        }
        printf("Apprentissage termine. Historique et poids sauvegardes dans 'resultats.txt'.\n\n");

        /* 5. Evaluation sur le jeu de test (en kWh) */
        double mae = 0.0, ss_res = 0.0, ss_tot = 0.0, moy_reel = 0.0;

        for (int k = 0; k < n_test; k++) {
            moy_reel += test[k].y * (max_y - min_y) + min_y;
        }
        moy_reel /= n_test;

        for (int k = 0; k < n_test; k++) {
            propagation_avant(&r, test[k].x);
            double pred_kwh = r.out[0] * (max_y - min_y) + min_y;
            double reel_kwh = test[k].y * (max_y - min_y) + min_y;
            double diff = pred_kwh - reel_kwh;
            mae += fabs(diff);
            ss_res += diff * diff;
            ss_tot += (reel_kwh - moy_reel) * (reel_kwh - moy_reel);
        }
        printf("Evaluation sur jeu de test :\n");
        printf("  RMSE = %.1f kWh\n", sqrt(ss_res / n_test));
        printf("  MAE  = %.1f kWh\n", mae / n_test);
        printf("  R2   = %.3f\n", 1.0 - ss_res / ss_tot);

        /* 6. Prediction interactive */
        printf("\n--- PREDICTION INTERACTIVE ---\n");
        double usr_in[N_IN];

        printf("TempInt (C) [ex: 21.0] : ");     scanf("%lf", &usr_in[0]);
        printf("TempExt (C) [ex: 10.5] : ");     scanf("%lf", &usr_in[1]);
        printf("Humidite (%%) [ex: 50.0] : ");   scanf("%lf", &usr_in[2]);
        printf("Luminosite (lux) [ex: 300] : "); scanf("%lf", &usr_in[3]);
        printf("Presence (0 ou 1) : ");          scanf("%lf", &usr_in[4]);

        for (int j = 0; j < N_IN; j++) {
            usr_in[j] = (usr_in[j] - min_x[j]) / (max_x[j] - min_x[j]);
        }

        propagation_avant(&r, usr_in);
        double conso_prevue = r.out[0] * (max_y - min_y) + min_y;

        printf("\n=> CONSOMMATION PREVUE : %.1f kWh\n", conso_prevue);
    }
    return 0;
}