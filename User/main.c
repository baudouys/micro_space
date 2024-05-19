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
#include "LPC17xx.h"
#include "globaldec.h"
#include "joystick.h"





//===========================================================//
// 						Function: Main
//===========================================================//
int main(void){
	int i = 0;
	int x = 0;
	int y = 0;

	initialisation_timer_capteur();
	lcd_Initializtion(); // init pinsel ecran et init LCD

	lcd_SetCursor(0,0);
	rw_data_prepare();
	effacer_buffer();
	while(1){
		if (Flag_capteur == TRUE)
		{
			i += 1;
			i %= 15;
			switch (Etat_joystick){
				case A : 
					x += 8;
					break;
				case B :
					y += 8;
					break;
				case C :
					y -= 8;
					break;
				case D :
					x -= 8;
					break;
				case CTR :
					x = 100;
					y = 100;
					break;
				case RAS : 
					break;
			}
			effacer_buffer();
			dessiner_george(x,y,i);
			charger_GRAM(); // 33.6 ms latency to write all that
			Update_Joystick();
			Flag_capteur = FALSE;	
		}
	}
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
