//===========================================================//
// Projet Micro - SNUM1 - ENSSAT - S2 2024   							   //
//===========================================================//
// File                : Micro_Space
// Hardware Environment: Open1768
// Build Environment   : Keil µVision
//===========================================================//

// Inclusion des fichiers donn�s initialement
#include "lpc17xx_gpio.h"
#include "lpc17xx_pinsel.h"
#include "lpc17xx_libcfg_default.h"
#include "touch\ili_lcd_general.h"
#include "touch\lcd_api.h"
#include "affichagelcd.h"
#include "touch\timer_kivabien.h"
#include "LPC17xx.h"
#include "globaldec.h"
#include "communicationbluetooth.h"
#include "touch/CAD.h"
#include "touch/capteurs.h"
#include "GestionMana.h"
#include "son.h"
#include "historique.h"
#include "touch\sort.h"

//===========================================================//
// 						Function: Main
//===========================================================//
int main(void){
	PINSEL_CFG_Type config;
	int i = 0;
	config.Portnum = 0;
	config.Pinnum = 1;
	config.Funcnum = 0;
	config.Pinmode = PINSEL_PINMODE_PULLDOWN;
	config.OpenDrain = PINSEL_PINMODE_NORMAL;
	PINSEL_ConfigPin(&config);
	GPIO_SetDir(0,(1<<1),1);

	position_joueur = 2;
	crash = FALSE;
	mana = 5;
	lcd_Initializtion(); // init pinsel ecran et init LCD
	InitSpeaker();
	InitTimer1();
	init_histo();
	init_ADC();
	initialisation_timer();
	initialisation_capteur();
	InitialisationBluetooth(); // Initialisation du bluetooth
	AffichageMana();

	lcd_SetCursor(0, 0);
	rw_data_prepare();
	effacer_buffer();

	while (1){
		if(Flag_capteur){
			ADC_CONTROL_REGISTER |= (1<<24); // On lance une acquisition MAINTENANT
			Flag_capteur = FALSE;
			lecture_ADC();
		  acquisition_capteur();
		  deplacement_joueur();
			Capteur_contact_a = Capteur_contact_n; // Comme on va faire une nouvelle acquisition pour le capteur on stocke son etats actuel afin de comparer par la suite
	    capteur_moisissure_a = capteur_moisissure_n; // idem
		}
		if(capteur_moisissure_n){GPIO_SetValue(0,(1<<1));}
		else{GPIO_ClearValue(0,(1<<1));}
		if(Flag_affichage){
			i += 1;
			i %= 15;
			effacer_buffer();
			dessiner_george(position_joueur,i);
			charger_GRAM(); // 33.6 ms latency to write all that
			Flag_affichage = FALSE;
		}
		if (Flag_mana){
			Flag_mana = FALSE;
			AffichageMana();
		}
		if (Flag_message){ // Si un message bluetooth est detecte (mis � 1 dans l'interruption)
			DiminutionMana();
			Flag_message = FALSE; // on repasse le messagebluetooth � 0
		}
	}
}


//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
