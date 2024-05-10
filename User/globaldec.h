#include "constantes.h" // fichier contenant toutes les constantes du projet
#include <stdint.h>
#include "lpc17xx_i2c.h"

#ifndef GLOBALDEC_H
#define GLOBALDEC_H
// mettez ici toutes les déclarations de variables globales

char chaine[30]; // buffer pour l'affichage sur le LCD
uint16_t touch_x, touch_y ;

Bool Flag_capteur; // Flag pour l'échantillonage des capteurs d'humidité et de contact
Bool Flag_affichage; // Flag pour donner une nouvelle composition d'image
Bool Capteur_contact_a; // Permet de garder en mémoire si précédemment le capteur de contact est appuyé
Bool Capteur_contact_n; // Permet de garder en mémoire si actuellement le capteur de contact est appuyé
Bool Capteur_moisissure_a; // Permet de garder en mémoire si précédemment le capteur de moisisure est appuyé
Bool Capteur_moisissure_n; // Permet de garder en mémoire si actuellement le capteur de moisisure est appuyé
unsigned char position_joueur; // 0 pour l'extreme gauche et 3 pour l'extreme droite
unsigned char mana; // Variable qui donne la valeur de mana actuelle
unsigned char incrementeur_capteur_mana; // Variable qui va permettre de faire plusieurs acquisitions des capteurs durant le meme tour d'incrémentation du mana
unsigned char vitesse_defilement; // Permettre de modifier le temps que met le timer pour envoyer un ordre d'affichage et donc faire un affichage a vitesse variable
#endif
