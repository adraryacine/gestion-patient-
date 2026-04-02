#include <stdio.h>
#include <stdlib.h>
#include "file.h"

// yasmine arab: implementation de la partie 2 (file d'attente)
void initialiserFile(Filedattente *file) {
    file->debut = NULL;
    file->fin = NULL;
}

void ajouterFile(Filedattente *file, patient p) {
    node *nouveau = (node *)malloc(sizeof(node));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return;
    }

    nouveau->record = p;
    nouveau->next = NULL;

    if (file->fin == NULL) {
        file->debut = nouveau;
        file->fin = nouveau;
    } else {
        file->fin->next = nouveau;
        file->fin = nouveau;
    }
}

patient retirerFile(Filedattente *file) {
    patient p_vide = {"", 0, ' ', 0};
    if (file->debut == NULL) {
        printf("La file est vide.\n");
        return p_vide;
    }

    node *temp = file->debut;
    patient p = temp->record;
    file->debut = file->debut->next;
    if (file->debut == NULL) {
        file->fin = NULL;
    }
    free(temp);
    return p;
}

void afficherFile(Filedattente *file) {
    if (file->debut == NULL) {
        printf("  Aucun patient en attente.\n");
        return;
    }

    node *courant = file->debut;
    int i = 1;
    while (courant != NULL) {
        printf("  %d. Ticket #%d | %s | %d ans | %c\n",
               i,
               courant->record.ticket,
               courant->record.nom,
               courant->record.age,
               courant->record.sexe);
        courant = courant->next;
        i++;
    }
}

void libererFile(Filedattente *file) {
    while (file->debut != NULL) {
        node *temp = file->debut;
        file->debut = file->debut->next;
        free(temp);
    }
    file->fin = NULL;
}
