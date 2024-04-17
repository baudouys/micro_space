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
#include "global.h" // fichier contenant toutes les déclarations de variables globales




//===========================================================//
// 						Function: Main
//===========================================================//
int main(void)

{
	int n;
	Bool Clock = 0; // Représentation de la Clock
	int i = 0;
	initialisation_timer_capteur();
	// Init(); // init variable globales et pinsel son et IR => à faire
	lcd_Initializtion(); // init pinsel ecran et init LCD
						 // affichage sur l'écran d'un exemple de 4 carrés de couleur et d'une chaine de caractère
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
			if (Clock == 0) {
					Clock = 1;
				dessiner_joueur(1,10+2*i,10);
			} else {
				Clock = 0;
				effacer_joueur(1,10+2*i,10);	
				i = (i + 1)%270+10;
			}
			Flag_capteur = 0;
		}
	}
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
