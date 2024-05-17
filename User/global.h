#include "constantes.h" // fichier contenant toutes les constantes du projet, vide ici
#include <stdint.h>
#include "lpc_types.h"


// Mise à disposition des variables de globadec.h

extern char chaine[30]; // Pour l'affichage sur le LCD
extern uint16_t touch_x, touch_y ;
extern Bool Flag_capteur;
extern Bool Flag_affichage;
extern Bool Flag_mana;
extern Bool Flag_message;
extern Bool Capteur_contact_a;
extern Bool Capteur_contact_n;
extern Bool Capteur_moisissure_a;
extern Bool Capteur_moisissure_n;
extern unsigned char position_joueur;
extern int mana;
extern unsigned char incrementeur_capteur_mana;
extern unsigned char vitesse_defilement;
extern char MessageRecu;
extern char MessageEnvoye[10];
extern unsigned char sort;
extern Bool vitesse_augmenter;
