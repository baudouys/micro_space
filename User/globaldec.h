#include <stdint.h>
//#include "lpc17xx_i2c.h"

//Declarations des variables globales utiles au projet

char chaine[30]; // Pour l'affichage sur le LCD
uint16_t touch_x, touch_y ;
int messagebluetooth;	// Variable pour detecter si un message est reçu
char MessageRecu;	// Variable pour stocker le message reçu
char MessageEnvoye[10];

int mana;	// Gestion du mana du joueur téléphone


