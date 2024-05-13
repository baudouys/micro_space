//===========================================================//
// Projet Micro - INFO1 - ENSSAT - S2 2018							     //
//===========================================================//
// File                : Programme de d�part
// Hardware Environment: Open1768
// Build Environment   : Keil �Vision
//===========================================================//

//Inclusion des fichiers donn�s initialement
#include "lpc17xx_gpio.h"
#include "lpc17xx_pinsel.h"
#include "lpc17xx_libcfg_default.h"
#include "touch\ili_lcd_general.h"
#include "touch\lcd_api.h"
#include "affichagelcd.h"
#include "touch\touch_panel.h"
#include "touch\timer_kivabien.h"
#include "touch\capteurs.h"
#include "LPC17xx.h"
#include <stdio.h>
#include "globaldec.h"
#include "communicationbluetooth.h"
#include "GestionMana.h"

//===========================================================//
// Function: Main
//===========================================================//
int main(void){
	position_joueur = 2;
	mana = 5;
	initialisation_timer();
	initialisation_capteurs();
	InitialisationBluetooth(); // Initialisation du bluetooth
  AffichageMana();
	
	// Lorsque la vitesse est multipli�e par 2 il faut executer la ligne suivante:
	// vitesse_defilement = 1;
	// Il faut �galement penser � interdire d'augmenter de nouveau la vitesse
	
  while(1){
    if(Flag_capteur){
			Flag_capteur = FALSE;
		  acquisition_capteurs();
		  deplacement_joueur();
			Capteur_contact_a = Capteur_contact_n; // Comme on va faire une nouvelle acquisition pour le capteur on stocke son etats actuel afin de comparer par la suite
	    Capteur_moisissure_a = Capteur_moisissure_n; // idem
		}
	  if(Flag_affichage){
		  Flag_affichage = FALSE;
		  // Voir avec George ...
	  }
		if(Flag_mana){
		  Flag_mana = FALSE;
			AffichageMana();
		}
    if(Flag_message){	// Si un message bluetooth est detecte (mis � 1 dans l'interruption)
			DiminutionMana();
			Flag_message = FALSE;	// on repasse le messagebluetooth � 0
		}
  }
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
