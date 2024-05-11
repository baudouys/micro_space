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
#include "globaldec.h"


void InitialisationGPIO() {
	GPIO_SetDir(0, (1 << 0), 1);
}


void AllumerLed() {
	GPIO_ClearValue(0, (1<<0));
}



void EteindreLed() {
	GPIO_SetValue(0, (1<<0)); 
}


//===========================================================//
// 						Function: Main
//===========================================================//
int main(void)

{
	int i = 0;
	int cpt = 0;
	int EtatLed;
	initialisation_timer_capteur();
	//initialisation_capteurs();
	InitialisationGPIO();
	position_joueur = 2;
	position_joueur_prec = position_joueur;
	mana = 100;

	lcd_Initializtion(); // init pinsel ecran et init LCD
	lcd_SetCursor(0,0);
	clean_buffer();
	EteindreLed();
	rw_data_prepare();
	while(1)
	{ 
		// pour l'instant, le main fait juste quelques inits ...
		if (Flag_capteur == TRUE)
		{
			cpt++;
			cpt %= 4;
			if (cpt == 0){
			i += 7;
			
			load_GRAM(); // 33.6 ms latency to write all that 
			}
			else if (cpt == 2){
				clean_buffer();
				dessiner_test(i,0);
			}
			
			
			Flag_capteur = FALSE;	
			position_joueur_prec = position_joueur;
			
			acquisition_capteurs();
			deplacement_joueur();
			Capteur_contact_a = Capteur_contact_n;		 // Comme on va faire une nouvelle acquisition pour le capteur on stocke son etats actuel afin de comparer par la suite
			Capteur_moisissure_a = Capteur_moisissure_n; // idem
		}
	}
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
