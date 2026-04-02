// khaoua youcef - 
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "structures.h"
#include "file.h"
// yasmine arab: integration du module partie 2 (file.c / file.h)
#include "observation.h"
// warda: integration de la partie 4 (patients sous observation) et organisation du menu
//  GESTION DU COMPTEUR DE TICKETS

void ticketplus(int *numero) {
    FILE *f = fopen("compteur.txt", "r");
    if (f == NULL) {
        *numero = 0;
        return;
    }
    fscanf(f, "%d", numero);
    fclose(f);
}

void sauvegarderTicket(int numero) {
    FILE *f = fopen("compteur.txt", "w");
    if (f == NULL) return;
    fprintf(f, "%d", numero);
    fclose(f);
}

int maxTicketDansHistorique() {
    FILE *f = fopen("fichier1.txt", "r");
    if (f == NULL) {
        return 0;
    }

    char ligne[256];
    int maxTicket = 0;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        int ticket = 0;
        if (sscanf(ligne, "Ticket:%d", &ticket) == 1) {
            if (ticket > maxTicket) {
                maxTicket = ticket;
            }
        }
    }
    fclose(f);
    return maxTicket;
}

// partie 2 deplacee dans file.c (yasmine arab)

void retirerEspacesFin(char *s) {
    int len = (int)strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }
}

void viderBufferLigne() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void chargerFileDepuisHistorique(Filedattente *file) {
    FILE *f = fopen("fichier1.txt", "r");
    if (f == NULL) {
        return;
    }

    char ligne[256];
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        patient p;
        char nomBrut[MAXNOM + 5];
        if (sscanf(ligne, "Ticket:%d | Nom:%54[^|] | Age:%d | Sexe:%c",
                   &p.ticket, nomBrut, &p.age, &p.sexe) == 4) {
            nomBrut[MAXNOM - 1] = '\0';
            strncpy(p.nom, nomBrut, MAXNOM - 1);
            p.nom[MAXNOM - 1] = '\0';
            retirerEspacesFin(p.nom);
            ajouterFile(file, p);
        }
    }
    fclose(f);
}


//  SAUVEGARDE PATIENT DANS FICHIER


void sauvegarderPatient(patient p) {
    FILE *f = fopen("fichier1.txt", "a");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir fichier1.txt\n");
        return;
    }
    fprintf(f, "Ticket:%d | Nom:%s | Age:%d | Sexe:%c\n",
            p.ticket, p.nom, p.age, p.sexe);
    fclose(f);
}

//  SAISIE D'UN PATIENT


patient saisirPatient(int numero_ticket) {
    patient p;
    p.ticket = numero_ticket;

    printf("  Nom et prenom : ");
    if (scanf(" %49[^\n]", p.nom) != 1) {
        strcpy(p.nom, "Inconnu");
    }
    viderBufferLigne();

    do {
        printf("  Age           : ");
        if (scanf("%d", &p.age) != 1) {
            printf("  Age invalide. Entrez un nombre.\n");
            p.age = -1;
        }
        viderBufferLigne();
    } while (p.age < 0);

    char choix;
    do {
        printf("  Sexe (M/F)    : ");
        if (scanf(" %c", &choix) != 1) {
            choix = ' ';
        }
        viderBufferLigne();
        choix = toupper(choix);
        if (choix != 'M' && choix != 'F')
            printf("  Choix invalide, entrez M ou F.\n");
    } while (choix != 'M' && choix != 'F');
    p.sexe = choix;

    return p;
}

//  AFFICHAGE DU MENU


void afficherMenu() {
    printf("\n========================================\n");
    printf("     GESTION DES URGENCES - MENU\n");
    printf("========================================\n");
    printf("  1. Enregistrer un patient\n");
    printf("  2. Afficher la file d'attente\n");
    printf("  3. Appeler le prochain patient\n");
    printf("  4. Orienter vers le medecin\n");
    printf("  5. Patients sortis\n");
    printf("  6. Patients transferes\n");
    printf("  7. Patients sous observation\n");
    printf("  8. Nombre total de patients\n");
    printf("  0. Quitter\n");
    printf("========================================\n");
    printf("  Votre choix : ");
}


//  MAIN


int main() {
    int nombre = 0;
    int reponse;
    Filedattente file;
    listesdObservation *observation;
    // yasmine arab: appel des fonctions de la partie 2 (module file.c)
    initialiserFile(&file);
    initialiserObservation(&observation);
    chargerFileDepuisHistorique(&file);

    ticketplus(&nombre);
    {
        int maxHistorique = maxTicketDansHistorique();
        if (maxHistorique > nombre) {
            nombre = maxHistorique;
            sauvegarderTicket(nombre);
        }
    }

    do {
        afficherMenu();
        if (scanf("%d", &reponse) != 1) {
            printf("\n  Entree invalide, tapez un nombre.\n");
            reponse = -1;
        }
        viderBufferLigne();

        switch (reponse) {

            case 1: {
                nombre++;
                patient p = saisirPatient(nombre);
                ajouterFile(&file, p);
                sauvegarderPatient(p);
                sauvegarderTicket(nombre);
                printf("\n  ✔ Patient enregistré — Ticket #%d\n", p.ticket);
                break;
            }

            case 2:
                printf("\n--- File d'attente ---\n");
                afficherFile(&file);
                break;

            case 3: {
                printf("\n--- Prochain patient ---\n");
                patient p = retirerFile(&file);
                if (p.ticket != 0)
                    printf("  Patient appelé : %s (Ticket #%d)\n", p.nom, p.ticket);
                break;
            }

            case 7: { // warda: partie 4 integree ici
                int choixObs;
                do {
                    printf("\n--- Gestion des patients sous observation ---\n");
                    printf("  1. Ajouter un patient sous observation\n");
                    printf("  2. Retirer un patient de l'observation\n");
                    printf("  3. Afficher les patients sous observation\n");
                    printf("  0. Retour menu principal\n");
                    printf("  Votre choix : ");
                    if (scanf("%d", &choixObs) != 1) {
                        printf("  Entree invalide, tapez un nombre.\n");
                        choixObs = -1;
                    }
                    viderBufferLigne();

                    switch (choixObs) {
                        case 1: {
                            printf("\n  Appel du patient depuis la file...\n");
                            patient p = retirerFile(&file);
                            if (p.ticket == 0) {
                                break;
                            }

                            int lit;
                            printf("  Numero du lit : ");
                            if (scanf("%d", &lit) != 1) {
                                lit = -1;
                            }
                            viderBufferLigne();

                            if (ajouterPatientObservation(&observation, p, lit)) {
                                printf("  Patient %s (Ticket #%d) placé au lit %d.\n",
                                       p.nom, p.ticket, lit);
                            } else {
                                printf("  Echec : lit invalide/occupe. Patient remis en file.\n");
                                ajouterFile(&file, p);
                            }
                            break;
                        }

                        case 2: {
                            int ticket;
                            printf("\n  Ticket du patient a retirer : ");
                            if (scanf("%d", &ticket) != 1) {
                                ticket = -1;
                            }
                            viderBufferLigne();
                            if (retirerPatientObservation(&observation, ticket)) {
                                printf("  Patient retire de l'observation.\n");
                            } else {
                                printf("  Aucun patient trouve avec ce ticket.\n");
                            }
                            break;
                        }

                        case 3:
                            printf("\n  Liste des patients sous observation :\n");
                            afficherPatientsObservation(observation);
                            break;

                        case 0:
                            break;

                        default:
                            printf("  Choix invalide.\n");
                            break;
                    }
                } while (choixObs != 0);
                break;
            }

            case 0:
                printf("\n  Programme arrêté. Au revoir !\n");
                break;

            default:
                printf("\n  Choix invalide, réessayez.\n");
                break;
        }

    } while (reponse != 0);

    libererFile(&file);
    libererObservation(&observation);
    return 0;
}