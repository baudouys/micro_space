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
	int i = 10;
	int j = 100;
	int k = 200;
	initialisation_timer_capteur();
	// Init(); // init variable globalwes et pinsel son et IR => à faire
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
	lcd_clear(Black);
	
	while(1){ 
	// pour l'instant, le main fait juste quelques inits ...
		dessiner_joueur(1);
		if (1 == 1) {
			effacer_qqc(asteroid,120,i-10);
			dessiner_qqc(asteroid,120, i);
			
			effacer_qqc(asteroid,65,i-10);
			dessiner_qqc(asteroid,65, i);
			
			effacer_qqc(asteroid,8,i-10);
			dessiner_qqc(asteroid,8, i);
			
			effacer_qqc(asteroid,180,i-10);
			dessiner_qqc(asteroid,180, i);
			
			effacer_qqc(iss_wing_destoyed,120,j-10);
			dessiner_qqc(iss_wing_destoyed,120, j);
			
			effacer_qqc(iss_wing_destoyed,65,j-10);
			dessiner_qqc(iss_wing_destoyed,65, j);
			
			effacer_qqc(iss_wing_destoyed,8,j-10);
			dessiner_qqc(iss_wing_destoyed,8, j);
			
			effacer_qqc(iss_wing_destoyed,180,j-10);
			dessiner_qqc(iss_wing_destoyed,180, j);
			
			effacer_qqc(iss_wing_destoyed_v2,120,k-10);
			dessiner_qqc(iss_wing_destoyed_v2,120, k);
			
			effacer_qqc(iss_wing_destoyed_v2,65,k-10);
			dessiner_qqc(iss_wing_destoyed_v2,65, k);
			
			effacer_qqc(iss_wing_destoyed_v2,8,k-10);
			dessiner_qqc(iss_wing_destoyed_v2,8, k);
			
			effacer_qqc(iss_wing_destoyed_v2,180,k-10);
			dessiner_qqc(iss_wing_destoyed_v2,180, k);
			
				
			i = (i + 10);
			if (i > 280){
				effacer_qqc(asteroid,120,i-10);
				effacer_qqc(asteroid,65,i-10);
				effacer_qqc(asteroid,8,i-10);
				effacer_qqc(asteroid,180,i-10);
				i = 0;
				// effacer
			}
			
			j = (j + 10);
			if (j > 280){
				effacer_qqc(asteroid,120,j-10);
				effacer_qqc(asteroid,65,j-10);
				effacer_qqc(asteroid,8,j-10);
				effacer_qqc(asteroid,180,j-10);
				j = 0;
				// effacer
			}
			
			k = (k + 10);
			if (k > 280){
				effacer_qqc(iss_wing_destoyed_v2,120,k-10);
				effacer_qqc(iss_wing_destoyed_v2,65,k-10);
				effacer_qqc(iss_wing_destoyed_v2,8,k-10);
				effacer_qqc(iss_wing_destoyed_v2,180,k-10);
				k = 0;
				// effacer
			}
		}
		Flag_capteur = 0;
		
		
	}
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
