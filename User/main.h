#ifndef MAIN_H
#define MAIN_H

#include "lpc17xx_gpio.h"											// Temporaire
#include "lpc17xx_pinsel.h"										// Idem

#include "lpc17xx_libcfg_default.h"						// check_failed
#include "touch\ili_lcd_general.h"						// Driver affichage

#include "affichagelcd.h"											// Affichage ecran
#include "touch\timer_kivabien.h"							// Timer 2 et 3
#include "communicationbluetooth.h"						// Module bluetooth
#include "touch\CAD.h"												// ADC
#include "touch\capteurs.h"										// Capteurs
#include "GestionMana.h"											// Synchronisation mana avec le tel
#include "son.h"
#include "historique.h"
#include "touch\sort.h"
#include "globaldec.h"

#endif
