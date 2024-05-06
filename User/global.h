#include "constantes.h" // fichier contenant toutes les constantes du projet
#include <stdint.h>
#include "lpc17xx_i2c.h"

// mettez ici toutes les "extern" correspondant aux d�clarations contenues dans globadec.h

extern char chaine[30]; // buffer pour l'affichage sur le LCD
extern uint16_t touch_x, touch_y ;
extern Bool Flag_capteur;
extern const tImage spaceship_withcolors;
extern const tImage asteroid;
extern const tImage iss_wing_destoyed_v2;
extern const tImage iss_wing_destoyed;
extern const tImage asteroid_v2;
