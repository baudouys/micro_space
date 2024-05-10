#include "constantes.h" // fichier contenant toutes les constantes du projet
#include <stdint.h>
#include "lpc_types.h"


// mettez ici toutes les "extern" correspondant aux déclarations contenues dans globadec.h

extern char chaine[30]; // buffer pour l'affichage sur le LCD
extern uint16_t touch_x, touch_y ;
extern Bool Flag_capteur;
extern Bool Flag_affichage;
extern Bool Capteur_contact_a;
extern Bool Capteur_contact_n;
extern Bool Capteur_moisissure_a;
extern Bool Capteur_moisissure_n;
extern unsigned char position_joueur;
extern unsigned char mana;
extern unsigned char incrementeur_capteur_mana;
extern unsigned char vitesse_defilement;
