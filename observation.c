#include <stdio.h>
#include <stdlib.h>
#include "observation.h"
// warda: implementation du module observation

void initialiserObservation(listesdObservation **tete) {
    *tete = NULL;
}

int litOccupe(listesdObservation *tete, int numero_lit) {
    listesdObservation *courant = tete;
    while (courant != NULL) {
        if (courant->numero_lit == numero_lit) {
            return 1;
        }
        courant = courant->next;
    }
    return 0;
}

int ajouterPatientObservation(listesdObservation **tete, patient p, int numero_lit) {
    if (numero_lit <= 0) {
        return 0;
    }
    if (litOccupe(*tete, numero_lit)) {
        return 0;
    }

    listesdObservation *nouveau = (listesdObservation *)malloc(sizeof(listesdObservation));
    if (nouveau == NULL) {
        return 0;
    }

    nouveau->record = p;
    nouveau->numero_lit = numero_lit;
    nouveau->next = *tete;
    *tete = nouveau;
    return 1;
}

int retirerPatientObservation(listesdObservation **tete, int ticket) {
    listesdObservation *courant = *tete;
    listesdObservation *precedent = NULL;

    while (courant != NULL) {
        if (courant->record.ticket == ticket) {
            if (precedent == NULL) {
                *tete = courant->next;
            } else {
                precedent->next = courant->next;
            }
            free(courant);
            return 1;
        }
        precedent = courant;
        courant = courant->next;
    }

    return 0;
}

void afficherPatientsObservation(listesdObservation *tete) {
    if (tete == NULL) {
        printf("  Aucun patient sous observation.\n");
        return;
    }

    listesdObservation *courant = tete;
    int i = 1;
    while (courant != NULL) {
        printf("  %d. Ticket #%d | %s | %d ans | %c | Lit %d\n",
               i,
               courant->record.ticket,
               courant->record.nom,
               courant->record.age,
               courant->record.sexe,
               courant->numero_lit);
        i++;
        courant = courant->next;
    }
}

void libererObservation(listesdObservation **tete) {
    listesdObservation *courant = *tete;
    while (courant != NULL) {
        listesdObservation *temp = courant;
        courant = courant->next;
        free(temp);
    }
    *tete = NULL;
}
