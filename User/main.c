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
#include <stdio.h>




//===========================================================//
// 						Function: Main
//===========================================================//
int main(void)
{
	int n;
	int i = 0;

	// Init(); // init variable globales et pinsel son et IR => à faire
	lcd_Initializtion(); // init pinsel ecran et init LCD
						 // affichage sur l'écran d'un exemple de 4 carrés de couleur et d'une chaine de caractère
	n = sprintf(chaine, "Ceci est un exemple      ");
	lcd_clear(Black);
	dessiner_ligne(239, 0, 319, 0, 'v', Yellow);
	dessiner_ligne(0, 319, 239, 0, 'h', Yellow);
	dessiner_ligne(0, 0, 239, 0, 'h', Yellow);
	dessiner_ligne(0, 0, 319, 0, 'v', Yellow);

	dessiner_ligne(3, 6, 319 - 12, 0, 'v', Green);
	dessiner_ligne(3 + 56, 6, 319 - 12, 0, 'v', Green);
	dessiner_ligne(2 * (56 + 3), 6, 319 - 12, 0, 'v', Green);
	dessiner_ligne(3 * (56 + 3), 6, 319 - 12, 0, 'v', Green);
	dessiner_ligne(4 * (56 + 3), 6, 319 - 12, 0, 'v', Green);
	dessiner_pixel(10, 30, White);
	dessiner_pixel(11, 29, White);
	dessiner_pixel(12, 28, White);
	dessiner_pixel(13, 27, White);
	dessiner_pixel(14, 26, White);
	dessiner_pixel(15, 25, White);
	dessiner_pixel(14, 24, White);
	dessiner_pixel(13, 23, White);
	dessiner_pixel(12, 22, White);
	dessiner_pixel(11, 21, White);
	dessiner_pixel(10, 20, White);
	dessiner_extra();
	

	touch_init(); // init pinsel tactile et init tactile 
	  
    while(1)  ; 
	// pour l'instant, le main fait juste quelques inits ...
	 
		
		
		
		
	}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
