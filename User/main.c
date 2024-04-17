//===========================================================//
// Projet Micro - INFO1 - ENSSAT - S2 2018							 //
//===========================================================//
// File                : Programme de départ
// Hardware Environment: Open1768	
// Build Environment   : Keil µVision
//===========================================================//

#include "lpc17xx_gpio.h"
#include "lpc17xx_pinsel.h"
#include "lpc17xx_libcfg_default.h"
#include "lpc17xx_timer.h"
#include "touch\ili_lcd_general.h"
#include "touch\lcd_api.h"
#include "affichagelcd.h"
#include "touch\touch_panel.h"
#include "touch\timer_kivabien.h"
#include "touch\capteurs.h"
#include "LPC17xx.h"

#include "globaldec.h" // fichier contenant toutes les déclarations de variables globales
#include <stdio.h>



//===========================================================//
// Function: Main
//===========================================================//
int main(void){
	initialisation_timer_capteur();
	initialisation_capteurs();
	position_joueur = 2;
	GPIO_SetDir(0, 0x3C0, 1);
	
  while(1){
    if(Flag_capteur){
			Flag_capteur = FALSE;
		  acquisition_capteurs();
		  deplacement_joueur();
			Capteur_contact_a = Capteur_contact_n; // Comme on va faire une nouvelle acquisition pour le capteur on stocke son etats actuel afin de comparer par la suite
	    Capteur_moisissure_a = Capteur_moisissure_n; // idem
		}
		GPIO_ClearValue(0,0x3C0);
		if(position_joueur == 0){GPIO_SetValue(0,0x40);}
		else if(position_joueur == 1){GPIO_SetValue(0,0x80);}
		else if(position_joueur == 2){GPIO_SetValue(0,0x100);}
		else{GPIO_SetValue(0,0x200);}
	}
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
