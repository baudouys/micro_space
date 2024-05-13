#include "constantes.h" // fichier contenant toutes les constantes du projet
#include <stdint.h>
#include "lpc17xx_i2c.h"


#ifndef GLOBALDEC_H
#define GLOBALDEC_H
// mettez ici toutes les d�clarations de variables globales

char chaine[30]; // buffer pour l'affichage sur le LCD
uint16_t touch_x, touch_y ;

Bool Flag_capteur; // flag pour l'�chantillonage des capteurs d'humidit� et de contact
Bool Flag_LED;
Bool Capteur_contact_a; // Permet de garder en m�moire si pr�c�demment le capteur de contact est appuy�
Bool Capteur_contact_n; // Permet de garder en m�moire si actuellement le capteur de contact est appuy�
Bool Capteur_moisissure_a; // Permet de garder en m�moire si pr�c�demment le capteur de moisisure est appuy�
Bool Capteur_moisissure_n; // Permet de garder en m�moire si actuellement le capteur de moisisure est appuy�
unsigned char position_joueur; // 0 pour l'extreme gauche et 3 pour l'extreme droite
unsigned char position_joueur_prec; // position crécednete du joueur
unsigned char compteur_tour; // Permet de compter combien d'affichages de joueur s�pare deux affichages d'asteroides
unsigned char mana; // Variable qui donne la valeur de mana actuelle
char Frame_buffer[(240 / 4) * 320]; // buffer pour l'affichage sur le LCD 
Type_etat_joystick Etat_joystick = RAS;
#endif
