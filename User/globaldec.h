#include <stdint.h>
#include "lpc17xx_i2c.h"
#include "historique.h"

#ifndef GLOBALDEC_H
#define GLOBALDEC_H
// mettez ici toutes les d�clarations de variables globales

char chaine[30]; // Pour l'affichage sur le LCD
uint16_t touch_x, touch_y ;

Bool Flag_capteur; // Flag pour l'�chantillonage des capteurs d'humidit� et de contact
Bool Flag_affichage; // Flag pour donner une nouvelle composition d'image
Bool Flag_mana;
Bool Flag_message;
Bool Capteur_contact_a; // Permet de garder en m�moire si pr�c�demment le capteur de contact est appuy�
Bool Capteur_contact_n; // Permet de garder en m�moire si actuellement le capteur de contact est appuy�
Bool Capteur_moisissure_a; // Permet de garder en m�moire si pr�c�demment le capteur de moisisure est appuy�
Bool Capteur_moisissure_n; // Permet de garder en m�moire si actuellement le capteur de moisisure est appuy�
Bool crash;
unsigned char position_joueur; // 0 pour l'extreme gauche et 3 pour l'extreme droite
unsigned char incrementeur_capteur_mana; // Variable qui va permettre de faire plusieurs acquisitions des capteurs durant le meme tour d'incr�mentation du mana
unsigned char vitesse_defilement; // Permettre de modifier le temps que met le timer pour envoyer un ordre d'affichage et donc faire un affichage a vitesse variable
int messagebluetooth;	// Variable pour detecter si un message est re�u
char MessageRecu;	// Variable pour stocker le message re�u
char MessageEnvoye[10];
unsigned char mana;	// Gestion du mana du joueur t�l�phone
el_histo historique[10];
char Frame_buffer[(240 / 4) * 320]; // buffer pour l'affichage sur le LCD
#endif
