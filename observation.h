#ifndef OBSERVATION_H
#define OBSERVATION_H

#include "structures.h"

void initialiserObservation(listesdObservation **tete);
int litOccupe(listesdObservation *tete, int numero_lit);
int ajouterPatientObservation(listesdObservation **tete, patient p, int numero_lit);
int retirerPatientObservation(listesdObservation **tete, int ticket);
void afficherPatientsObservation(listesdObservation *tete);
void libererObservation(listesdObservation **tete);

#endif
