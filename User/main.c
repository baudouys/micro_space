//===========================================================//
// Projet Micro - SNUM1 - ENSSAT - S2 2024   							   //
//===========================================================//
// File                : Micro_Space
// Hardware Environment: Open1768
// Build Environment   : Keil µVision
//===========================================================//

#include "main.h"

//===========================================================//
// 						Function: Main
//===========================================================//

int main(void){
	int i;

	position_joueur = 120;
	mana = 5;
	i = 0;
	Flag_capteur = FALSE;
	Flag_affichage = FALSE;
	Flag_mana = FALSE;
	crash = FALSE;
	Capteur_contact = FALSE; // Initialement on considere que les capteurs sont au repos
	Capteur_moisissure = FALSE; // idem
	incrementeur_capteur_mana = 1;  // On met le multiplicateur a 1
  vitesse_musique = 1;
	score = 0;
	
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
	
	while (!crash){
		if(Flag_capteur){
			ADC_CONTROL_REGISTER |= (1<<24); // On lance une acquisition MAINTENANT
			Flag_capteur = FALSE;
			lecture_ADC();
		  acquisition_capteur();
		  deplacement_joueur();
		}
		
		if(Flag_affichage){
			i += 1;
			i %= 15;
			effacer_buffer();
			afficher_historique();
			dessiner_george(position_joueur,i);
			charger_GRAM(); // 33.6 ms latency to write all that
			collision();
			maj();
			if (vitesse_augmenter){
				maj();
			}
			Flag_affichage = FALSE;
		}
		
		if (Flag_mana){
			Flag_mana = FALSE;
			AffichageMana();
		}
		
		if (Flag_message){ // Si un message bluetooth est detecte (mis a 1 dans l'interruption)
			Flag_message = FALSE; // on repasse le messagebluetooth a 0
			DiminutionMana();
			ajout_nouveau_sort();
		}
	}
}


//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
