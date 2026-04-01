# Philosophers - I never thought philosophy would be so deadly
This project has been created as part of the 42 curriculum by [Telvin/tzizi].

## Description
Philosophers est un projet d'introduction à la programmation concurrente et au multi-threading. Basé sur le célèbre problème du "Dîner des philosophes" d'Edsger Dijkstra, ce projet simule un groupe de philosophes assis autour d'une table ronde, alternant entre manger, dormir et penser.

L'enjeu technique majeur est la gestion des ressources partagées (les fourchettes) sans provoquer de deadlocks (blocages mutuels) ou de data races (accès concurrents instables), tout en respectant des contraintes de temps strictes pour éviter que les philosophes ne meurent de faim.

## Instructions
### Compilation
Le projet se compile via un Makefile à la racine du dossier philo/ :
```bash
cd philo && make
```
### Exécution
Le programme prend 4 ou 5 arguments :
```bash
./philo <nb_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [nb_must_eat]
```
- number_of_philosophers : Nombre de philosophes et de fourchettes.
- time_to_die : Temps (en ms) avant qu'un philosophe ne meurt s'il ne commence pas à manger.
- time_to_eat : Temps (en ms) nécessaire pour manger (nécessite deux fourchettes).
- time_to_sleep : Temps (en ms) passé à dormir.
- number_of_times_each_philosopher_must_eat (Optionnel) : La simulation s'arrête si tous ont mangé ce nombre de fois.
### Exemple:
```bash
./philo 5 800 200 200
```
## Choix Techniques & Règles Globales
- Multi-threading : Chaque philosophe possède son propre thread (pthread_create).
- Mutexes : Chaque fourchette est protégée par un mutex (pthread_mutex_t) pour garantir qu'une fourchette ne peut être utilisée que par un seul philosophe à la fois.
- Synchronisation : Mise en place d'un moniteur (soit un thread dédié, soit une vérification cyclique) pour surveiller l'état de santé des philosophes et arrêter la simulation instantanément en cas de décès.
- Zéro Data Race : Utilisation systématique de mutex pour protéger les variables partagées (comme l'état de chaque fourchette).

## Ressources
- https://fr.wikipedia.org/wiki/D%C3%AEner_des_philosophes#:~:text=%C3%89nonc%C3%A9%20du%20probl%C3%A8me,-Illustration%20du%20probl%C3%A8me&text=Il%20n'a%20aucune%20fourchette,que%20celle%20%C3%A0%20sa%20droite.
- https://www.codequoi.com/threads-mutex-et-programmation-concurrente-en-c/#d%C3%A9clarer-un-mutex
- https://www.geeksforgeeks.org/c/multithreading-in-c/
- https://www.ibm.com/docs/fr/aix/7.3.0?topic=programming-using-mutexes
