//===========================================================//
// Projet Micro - INFO1 - ENSSAT - S2 2018							 //
//===========================================================//
// File                : Programme de départ
// Hardware Environment: Open1768	
// Build Environment   : Keil µVision
//===========================================================//

//Inclusion des fichiers donnés initialement
#include "lpc17xx_gpio.h"
#include "lpc17xx_pinsel.h"
#include "lpc17xx_libcfg_default.h"
#include "touch\ili_lcd_general.h"
#include "touch\lcd_api.h"
#include "affichagelcd.h"
#include "touch\touch_panel.h"

//Inclusion des fichiers nécessaires au main
#include "globaldec.h" // fichier contenant toutes les déclarations de variables globales
#include "communicationbluetooth.h"
#include "GestionMana.h"

//Reste: - Attaques spéciales (Défilement accéléré, Bloc qui bouge de droite à gauche, ) 
//				- Augmentation de mana
//				- Code propre (Lignes inutiles, Commentaires, Indentation)

//===========================================================//
// Function: Main
//===========================================================//
int main(void)
  {	  
	// Initialisations 
	  int n; 
		lcd_Initializtion(); // Initialisation de l'ecran LCD, validation avec une première écriture
	  n=sprintf(chaine,"Ecran ok");
	  LCD_write_english_string (32,30,chaine,White,Blue);
	
		InitialisationBluetooth(); // Initialisation du bluetooth
		InitialisationMana(); // Initialisation du mana (jauge pour le joueur téléphone)
	
	
	// Boucle while qui regarde si un message bluetooth est reçu
    while(1){ 
			
			if (messagebluetooth == 1){	// Si un message bluetooth est detecte (mis à 1 dans l'interruption)
					InterruptionBluetooth() ; // actions à effectuer selon le message reçu 
					messagebluetooth = 0 ;	// on repasse le messagebluetooth à 0
			}
		}
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
