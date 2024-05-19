#include "constantes.h" // fichier contenant toutes les constantes du projet, vide ici
#include <stdint.h>
#include "lpc_types.h"
#include "historique.h"


// mettez ici toutes les "extern" correspondant aux d�clarations contenues dans globadec.h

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
extern Bool crash;
extern unsigned char position_joueur;
extern unsigned char incrementeur_capteur_mana;
extern unsigned char vitesse_defilement;
extern char MessageRecu;
extern char MessageEnvoye[10];
extern el_histo historique[10];
extern unsigned char mana;
extern char Frame_buffer[(240 / 4) * 320];

