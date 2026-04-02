#ifndef FILE_H
#define FILE_H

#include "structures.h"

// yasmine arab: partie 2 - gestion de la file d'attente
void initialiserFile(Filedattente *file);
void ajouterFile(Filedattente *file, patient p);
patient retirerFile(Filedattente *file);
void afficherFile(Filedattente *file);
void libererFile(Filedattente *file);

#endif
