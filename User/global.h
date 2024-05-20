#ifndef GLOBAL_H
#define GLOBAL_H

#include "constantes.h" // fichier contenant toutes les constantes du projet, vide ici
#include <stdint.h>
#include "lpc_types.h"
#include "historique.h"

#define NOMBRE_SORT 20

// Mise � disposition des variables de globadec.h

extern char chaine[30]; // Pour l'affichage sur le LCD
extern uint16_t touch_x, touch_y ;
extern Bool Flag_capteur;
extern Bool Flag_affichage;
extern Bool Flag_mana;
extern Bool Flag_message;
extern Bool Capteur_contact_a;
extern Bool Capteur_contact_n;
extern Bool capteur_moisissure_a;
extern Bool capteur_moisissure_n;
extern Bool crash;
extern unsigned char sort;
extern unsigned char position_joueur;
extern unsigned char incrementeur_capteur_mana;
extern Bool vitesse_augmenter;
extern char MessageRecu;
extern char MessageEnvoye[10];
extern el_histo historique[NOMBRE_SORT];
extern unsigned char mana;
extern char Frame_buffer[(240 / 4) * 320];
extern float vitesse_musique;

#endif
