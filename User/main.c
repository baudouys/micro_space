//===========================================================//
// Projet Micro - SNUM1 - ENSSAT - S2 2024   							 //
//===========================================================//
// File                : Micro_Space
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
#include "global.h"

//===========================================================//
// 						Function: Main
//===========================================================//
int main(void)

{
	initialisation_timer_capteur();

	initialisation_capteurs();
	position_joueur = 2;
	position_joueur_prec = position_joueur;
	mana = 0;

	lcd_Initializtion(); // init pinsel ecran et init LCD
						 
	lcd_clear(Black);
	dessiner_ligne(239, 0, 319, 0, 'v', Yellow);
	dessiner_ligne(0, 319, 239, 0, 'h', Yellow);
	dessiner_ligne(0, 0, 239, 0, 'h', Yellow);
	dessiner_ligne(0, 0, 319, 0, 'v', Yellow);

	dessiner_ligne(3, 6, 319 - 12, 0, 'v', Green);
	dessiner_ligne(1 * (56 + 3), 6, 319 - 12, 0, 'v', Green);
	dessiner_ligne(2 * (56 + 3), 6, 319 - 12, 0, 'v', Green);
	dessiner_ligne(3 * (56 + 3), 6, 319 - 12, 0, 'v', Green);
	dessiner_ligne(4 * (56 + 3), 6, 319 - 12, 0, 'v', Green);
	
	while(1){ 
	// pour l'instant, le main fait juste quelques inits ...
	if (Flag_capteur == TRUE)
	{
		position_joueur_prec = position_joueur;
		Flag_capteur = FALSE;
		acquisition_capteurs();
		deplacement_joueur();
		Capteur_contact_a = Capteur_contact_n;		 // Comme on va faire une nouvelle acquisition pour le capteur on stocke son etats actuel afin de comparer par la suite
		Capteur_moisissure_a = Capteur_moisissure_n; // idem
		if (position_joueur != position_joueur_prec){
		switch(position_joueur){
			case 0 : 
				effacer_joueur(0);
				effacer_joueur(1);
				effacer_joueur(2);
				effacer_joueur(3);	
				dessiner_joueur(0);
				break;
			case 1: 
				effacer_joueur(0);
				effacer_joueur(1);
				effacer_joueur(2);
				effacer_joueur(3);	
				dessiner_joueur(1);
				break;
			case 2 : 
				effacer_joueur(0);
				effacer_joueur(1);
				effacer_joueur(2);
				effacer_joueur(3);	
				dessiner_joueur(2);
				break;
			case 3 : 
				effacer_joueur(0);
				effacer_joueur(1);
				effacer_joueur(2);
				effacer_joueur(3);	
				dessiner_joueur(3);
				break;
		}
	}
	}
  }
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
