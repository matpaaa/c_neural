Valgrind : timeo@PCTimeo:/mnt/c/ESGI/Projet_C_Neural/c_neural$ printf '22\n14\n50\n600\n1\nn\n' | valgrind --leak-check=full ./energie
==2388== Memcheck, a memory error detector
==2388== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==2388== Using Valgrind-3.26.0 and LibVEX; rerun with -h for copyright info
==2388== Command: ./energie
==2388==
520 mesures valides chargees : 416 apprentissage, 104 test
Epoque 0 : MSE train = 0.019331, MSE test = 0.018873
Epoque 200 : MSE train = 0.001512, MSE test = 0.002560
Epoque 400 : MSE train = 0.001218, MSE test = 0.001964
Epoque 600 : MSE train = 0.001034, MSE test = 0.001612
Epoque 800 : MSE train = 0.000939, MSE test = 0.001453
Epoque 1000 : MSE train = 0.000908, MSE test = 0.001358
Epoque 1200 : MSE train = 0.000780, MSE test = 0.001201
Epoque 1400 : MSE train = 0.000727, MSE test = 0.001117
Epoque 1600 : MSE train = 0.000682, MSE test = 0.001064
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
