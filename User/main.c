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
#include "constantes.h"
#include "globaldec.h" // fichier contenant toutes les déclarations de variables globales




//===========================================================//
// 						Function: Main
//===========================================================//
int main(void)

{
	int i = 0;
	int j = 0;
	initialisation_timer_capteur();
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
		if (Flag_capteur == 1) {
			if (i == 0){
				effacer_joueur(0);
				effacer_joueur(1);
				effacer_joueur(2);
				effacer_joueur(3);
			}
			if (i == 1){
				dessiner_joueur(j);
				j = (j + 1)%4;
			}
			i = (i + 1)%2;
			Flag_capteur = 0;
		}
	}
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
