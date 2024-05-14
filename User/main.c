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
#include "joystick.h"





//===========================================================//
// 						Function: Main
//===========================================================//
int main(void){
	int i = 0;
	int cpt = 0;
	int x,y;
	char sym;
	Bool allume;
	PINSEL_CFG_Type config;
	allume = TRUE;
	config.Portnum = 0; // Configuration de P0.0 pour le capteur de contact
	config.Pinnum = 1;
	config.Funcnum = 0;
	config.Pinmode = PINSEL_PINMODE_PULLDOWN; // On configure un PULLDOWN, ainsi lorsque le capteur sera appuyé on lira un 1 et 0 sinon
	config.OpenDrain = PINSEL_PINMODE_NORMAL;
	PINSEL_ConfigPin(&config);
  GPIO_SetDir(0, 0x2, 1);
	
	
	initialisation_timer_capteur();
	initialisation_capteurs();
	position_joueur = 2;
	position_joueur_prec = position_joueur;
	mana = 100;
	lcd_Initializtion(); // init pinsel ecran et init LCD
	lcd_SetCursor(0,0);
	clean_buffer();
	rw_data_prepare();
	clean_buffer();
	x = 0;
	y = 0;
	while(1){
		if(Flag_LED){
		  Flag_LED = FALSE;
			if(allume){
  			GPIO_SetValue(0,0x2);
				allume = FALSE;
		  }
			else{
			  GPIO_ClearValue(0,0x2);
				allume = TRUE;
		  }
		}
		if (Flag_capteur == TRUE)
		{
		// 	i += 4;
		// 	switch (Etat_joystick){
		// 		case A : 
		// 			x += 4%LCD_WIDTH;
		// 			break;
		// 		case B :
		// 			sym = 1;
		// 			y += 4%LCD_HEIGHT;
		// 			break;
		// 		case C :
		// 			sym = 0;
		// 			y -= 4%LCD_HEIGHT;
		// 			break;
		// 		case D :
		// 			x -= 4%LCD_WIDTH;
		// 			break;
		// 		case CTR :
		// 			x = 100%LCD_WIDTH;
		// 			y = 100%LCD_HEIGHT;
		// 			break;
		// 		case RAS : 
		// 			break;
		// 	}
			
			for (y = 0; y < 320/8;y++){
				for(x = 0; x < 240/8;x++){
					
				}
			} 
			load_GRAM(); // 33.6 ms latency to write all that
			//Update_Joystick();
			
			
			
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
