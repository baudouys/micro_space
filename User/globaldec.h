#include "constantes.h" // fichier contenant toutes les constantes du projet
#include <stdint.h>
#include "lpc17xx_i2c.h"


#ifndef GLOBALDEC_H
#define GLOBALDEC_H
// mettez ici toutes les d�clarations de variables globales

char chaine[30]; // buffer pour l'affichage sur le LCD
uint16_t touch_x, touch_y ;

Bool Flag_capteur; // flag pour l'�chantillonage des capteurs d'humidit� et de contact
Bool Capteur_contact_a; // Permet de garder en m�moire si pr�c�demment le capteur de contact est appuy�
Bool Capteur_contact_n; // Permet de garder en m�moire si actuellement le capteur de contact est appuy�

#endif