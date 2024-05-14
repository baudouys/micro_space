#include "constantes.h" // fichier contenant toutes les constantes du projet
#include <stdint.h>
#include "lpc_types.h"

// mettez ici toutes les "extern" correspondant aux d�clarations contenues dans globadec.h

extern char chaine[30]; // buffer pour l'affichage sur le LCD
extern uint16_t touch_x, touch_y ;
extern Bool Flag_capteur;
extern Bool Capteur_contact_a;
extern Bool Capteur_contact_n;
extern Bool Capteur_moisissure_a;
extern Bool Capteur_moisissure_n;
extern unsigned char position_joueur;
extern unsigned char position_joueur_prec;
extern unsigned char compteur_tour;
extern unsigned char mana;
extern char Frame_buffer[(240 / 4) * 320];
extern Type_etat_joystick Etat_joystick;
extern Bool Flag_LED;

