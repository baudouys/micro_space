#include "initialisation.h"
#include "main.h"
#include "global.h"

void multiples_init(){
  Flag_capteur = FALSE;							// Initialement on a aucune action a faire, les flag sont a false
	Flag_affichage = FALSE;						// **
	Flag_mana = FALSE;								// **
	Flag_message = FALSE;							// **
	Capteur_contact = FALSE; 					// Initialement on considere que les capteurs sont au repos
	Capteur_moisissure = FALSE;				// **
	vitesse_augmenter = FALSE;				// Au depart la vitesse est normale
	crash = FALSE;										// On peut faire tourner le jeu avec crash a false
	mana = 5;													// Le joueur 2 commence la partie avec 5 points de mana pour eviter une attente au debut
	score = 0;												// Le score du joueur 1 est incrementer avec le mana mais commence a 0
	position_joueur = 120;						// Position plutot centrale pour commencer et multiple de 8 (important pour la gestion de la position)
	sort = 0;													// L'identifiant de sort est a 0 pour signifier pas de sort
	incrementeur_capteur_mana = 1;		// On prepare la premiere interruption de capteur asap (10 ms)
	vitesse_musique = 1;							// Au depart la vitesse est normale
	
  init_histo();											// Uniquement de la preparation, ne lance rien, on commence par ca
	init_ADC();												// **
	initialisation_capteur();					// **
	lcd_Initializtion();							// Initialisation ecran assez longue, on le fait au debut
	lcd_SetCursor(0, 0);							// **
	rw_data_prepare();								// **
	effacer_buffer();									// ** On a encore rien afficher
	InitialisationBluetooth();				// On lance le module Bluetooth
	AffichageMana();									// (Facultatif) On affiche le mana pour le joueur 2 une premiere fois
	InitSpeaker();										// Timer pour la musique, on lance la musique
	InitTimer1();											// **
	initialisation_timer();						// Timer capteur, mana, affichage. On lance vraiment le jeu
}
