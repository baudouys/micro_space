#include "lpc17xx_gpio.h"
#include "lpc17xx_timer.h"
#include "pitches.h"
 
// Déclaration des variables
Bool FlagTimer = FALSE ;							// état du timer
Bool NoteSuivante = FALSE ;							
int NoteFaite ;
int Creneau ;								// nombre de signaux à effectuer
int CreneauxEffectues ;			// nombre de signaux effectués
unsigned char Flag = 0;


TIM_MATCHCFG_Type speakermatch ; 											// Déclaration de la variable speakermatch
TIM_MATCHCFG_Type timer1match ; 											// Déclaration de la variable timer1match

// Définition des fréquences et durées des notes de la musique
int marioTheme[] = {
  NOTE_E5, NOTE_E5, REST, NOTE_E5, REST, NOTE_C5, NOTE_E5,
  NOTE_G5, REST, NOTE_G4, REST, 
  NOTE_C5, NOTE_G4, REST, NOTE_E4,
  NOTE_A4, NOTE_B4, NOTE_AS4, NOTE_A4,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, NOTE_F5, NOTE_G5,
  REST, NOTE_E5,NOTE_C5, NOTE_D5, NOTE_B4,
  NOTE_C5, NOTE_G4, REST, NOTE_E4,
  NOTE_A4, NOTE_B4, NOTE_AS4, NOTE_A4,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, NOTE_F5, NOTE_G5,
  REST, NOTE_E5,NOTE_C5, NOTE_D5, NOTE_B4,
  
  REST, NOTE_G5, NOTE_FS5, NOTE_F5, NOTE_DS5, NOTE_E5,
  REST, NOTE_GS4, NOTE_A4, NOTE_C4, REST, NOTE_A4, NOTE_C5, NOTE_D5,
  REST, NOTE_DS5, REST, NOTE_D5,
  NOTE_C5, REST,
  
  REST, NOTE_G5, NOTE_FS5, NOTE_F5, NOTE_DS5, NOTE_E5,
  REST, NOTE_GS4, NOTE_A4, NOTE_C4, REST, NOTE_A4, NOTE_C5, NOTE_D5,
  REST, NOTE_DS5, REST, NOTE_D5,
  NOTE_C5, REST,
  
  NOTE_C5, NOTE_C5, NOTE_C5, REST, NOTE_C5, NOTE_D5,
  NOTE_E5, NOTE_C5, NOTE_A4, NOTE_G4,
  
  NOTE_C5, NOTE_C5, NOTE_C5, REST, NOTE_C5, NOTE_D5, NOTE_E5,
  REST, 
  NOTE_C5, NOTE_C5, NOTE_C5, REST, NOTE_C5, NOTE_D5,
  NOTE_E5, NOTE_C5, NOTE_A4, NOTE_G4,
  NOTE_E5, NOTE_E5, REST, NOTE_E5, REST, NOTE_C5, NOTE_E5,
  NOTE_G5, REST, NOTE_G4, REST, 
  NOTE_C5, NOTE_G4, REST, NOTE_E4,
  
  NOTE_A4, NOTE_B4, NOTE_AS4, NOTE_A4,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, NOTE_F5, NOTE_G5,
  REST, NOTE_E5, NOTE_C5, NOTE_D5, NOTE_B4,
  
  NOTE_C5, NOTE_G4, REST, NOTE_E4,
  NOTE_A4, NOTE_B4, NOTE_AS4, NOTE_A4,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, NOTE_F5, NOTE_G5,
  REST, NOTE_E5, NOTE_C5, NOTE_D5, NOTE_B4,
  
  NOTE_E5, NOTE_C5, NOTE_G4, REST, NOTE_GS4,
  NOTE_A4, NOTE_F5, NOTE_F5, NOTE_A4,
  NOTE_D5, NOTE_A5, NOTE_A5, NOTE_A5, NOTE_G5, NOTE_F5,
  
  NOTE_E5, NOTE_C5, NOTE_A4, NOTE_G4,
  NOTE_E5, NOTE_C5, NOTE_G4, REST, NOTE_GS4,
  NOTE_A4, NOTE_F5, NOTE_F5, NOTE_A4,
  NOTE_B4, NOTE_F5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_D5,
  NOTE_C5, NOTE_E4, NOTE_E4, NOTE_C4,
  
  NOTE_E5, NOTE_C5, NOTE_G4, REST, NOTE_GS4,
  NOTE_A4, NOTE_F5, NOTE_F5, NOTE_A4,
  NOTE_D5, NOTE_A5, NOTE_A5, NOTE_A5, NOTE_G5, NOTE_F5,
  
  NOTE_E5, NOTE_C5, NOTE_A4, NOTE_G4,
  NOTE_E5, NOTE_C5, NOTE_G4, REST, NOTE_GS4,
  NOTE_A4, NOTE_F5, NOTE_F5, NOTE_A4,
  NOTE_B4, NOTE_F5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_D5,
  NOTE_C5, NOTE_E4, NOTE_E4, NOTE_C4,
  NOTE_C5, NOTE_C5, NOTE_C5, REST, NOTE_C5, NOTE_D5, NOTE_E5,
  REST,
  
  NOTE_C5, NOTE_C5, NOTE_C5, REST, NOTE_C5, NOTE_D5,
  NOTE_E5, NOTE_C5, NOTE_A4, NOTE_G4,
  NOTE_E5, NOTE_E5, REST, NOTE_E5, REST, NOTE_C5, NOTE_E5,
  NOTE_G5, REST, NOTE_G4, REST, 
  NOTE_E5, NOTE_C5, NOTE_G4, REST, NOTE_GS4,
  NOTE_A4, NOTE_F5, NOTE_F5, NOTE_A4,
  NOTE_D5, NOTE_A5, NOTE_A5, NOTE_A5, NOTE_G5, NOTE_F5,
  
  NOTE_E5, NOTE_C5, NOTE_A4, NOTE_G4,
  NOTE_E5, NOTE_C5, NOTE_G4, REST, NOTE_GS4,
  NOTE_A4, NOTE_F5, NOTE_F5, NOTE_A4,
  NOTE_B4, NOTE_F5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_D5,
  NOTE_C5, NOTE_E4, NOTE_E4, NOTE_C4,
  
  // Game over sound
  //NOTE_C5, NOTE_G4, NOTE_E4,
  //NOTE_A4, NOTE_B4, NOTE_A4, NOTE_GS4, NOTE_AS4, NOTE_GS4,
  //NOTE_G4, NOTE_D4, NOTE_E4
};

int marioDuree[] = {
  8, 8, 8, 8, 8, 8, 8, 4, 4, 8, 4, 4, 8, 4, 4, 4, 4, 8, 4, 8, 8, 8, 4, 8, 8, 8, 4,8, 8, 4, 4, 8, 4, 4, 4, 4, 8, 4, 8, 8, 8, 4, 8, 8, 
	8, 4, 8, 8, 4, 4, 8, 8, 8, 4, 8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 4, 8, 4, 2, 2, 4, 8, 8, 8, 4, 8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 4, 8, 4, 2, 
	2, 8, 4, 8, 8, 8, 4, 8, 4, 8, 2, 8, 4, 8, 8, 8, 8, 8, 1, 8, 4, 8, 8, 8, 4, 8, 4, 8, 2, 8, 8, 8, 8, 8, 8, 4, 4, 4, 4, 4, 4, 8, 4, 4,
  4, 4, 8, 4, 8, 8, 8, 4, 8, 8, 8, 4, 8, 8, 4, 4, 8, 4, 4, 4, 4, 8, 4, 8, 8, 8, 4, 8, 8, 8, 4, 8, 8, 4, 8, 4, 8, 4, 4, 8, 4, 8, 2, 8, 
	8, 8, 8, 8, 8, 8, 4, 8, 2, 8, 4, 8, 4, 4, 8, 4, 8, 2, 8, 4, 8, 8, 8, 8, 8, 4, 8, 2, 8, 4, 8, 4, 4, 8, 4, 8, 2, 8, 8, 8, 8, 8, 8, 8, 
	4, 8, 2, 8, 4, 8, 4, 4, 8, 4, 8, 2, 8, 4, 8, 8, 8, 8, 8, 4, 8, 2, 8, 4, 8, 8, 8, 8, 8, 1, 8, 4, 8, 8, 8, 4, 8, 4, 8, 2, 8, 8, 8, 8,
	8, 8, 4, 4, 4, 4, 4, 8, 4, 8, 4, 4, 8, 4, 8, 2, 8, 8, 8, 8, 8, 8, 8, 4, 8, 2, 8, 4, 8, 4, 4, 8, 4, 8, 2, 8, 4, 8, 8, 8, 8, 8, 4, 8,
	2,
  
  //game over sound
  //4, 4, 4,
  //8, 8, 8, 8, 8, 8,
  //8, 8, 2
};


/* PROGRAMMATION DU SPEAKER POUR LA MUSIQUE DE FOND (TIMER0) */
void InitSpeaker(){
	TIM_TIMERCFG_Type speaker ; 													// Déclaration de la variable myconfig
	
	GPIO_SetDir(0, 1<<26, 1);															// on met le speaker en sortie
	speaker.PrescaleOption = TIM_PRESCALE_USVAL ;					// configuration du registre PR -> valeur en microseconde
	speaker.PrescaleValue = 1	; 													// Précision à la microseconde
	
	TIM_Init(LPC_TIM0, TIM_TIMER_MODE, &speaker) ;				// configuration du Timer
	
	/* CONFIGURATION DE LA VARIABLE speakermatch */
	speakermatch.MatchChannel = 0 ;
	speakermatch.ResetOnMatch = ENABLE ;									// Reset sur le match autorisé
	speakermatch.StopOnMatch = DISABLE ;									// Stop sur le match non autorisé
	speakermatch.IntOnMatch = ENABLE ;
	//speakermatch.MatchValue = 10 ;												// valeur du match
	speakermatch.ExtMatchOutputType = 0 ;
	
	TIM_ConfigMatch(LPC_TIM0, &speakermatch) ;						// Configuration du match
	
	NVIC_EnableIRQ(TIMER0_IRQn) ; 												// Autorisation des interruptions pour le timer0
	
	TIM_Cmd(LPC_TIM0, ENABLE) ; 													// Démarrage du Timer
	
	Creneau = 0 ;								// nombre de signaux à effectuer
	CreneauxEffectues = 0 ;			// nombre de signaux effectués
	
}

/* ROUTINE D'INTERRUPTION DU TIMER0 */ 
void TIMER0_IRQHandler(){																// Nom de fonction à respecter sinon pas d'intérruption possible

	//CreneauxEffectues = CreneauxEffectues + 1 ;							// on incremente le compteur
	
	if(!FlagTimer){
		GPIO_SetValue(0, 1 << 26) ;
		FlagTimer = TRUE ;
	}
	else {
		GPIO_ClearValue(0, 1 << 26) ;
		FlagTimer = FALSE ;
	}
	//if(Creneau <= CreneauxEffectues){
	//	NoteSuivante = FALSE ;
	//}
	
	TIM_ClearIntPending(LPC_TIM0,TIM_MR0_INT) ; 						// Acquittement (sinon interruption bizarre : non respect des 10ms)
	
}


void JouerUneNote(float f, int t){
	//if(!NoteSuivante){
		
		
		//speakermatch.MatchValue = 1000000/f;   											 // On joue la note
   	speakermatch.MatchValue = (int)(1/f*1000000);
	
		TIM_ConfigMatch(LPC_TIM0,&speakermatch);
   	TIM_ResetCounter(LPC_TIM0);   	 											// On reset le timer	 
		TIM_Cmd(LPC_TIM0, ENABLE);   	 												// On allume le timer 
		
   	//Creneau = f * t ;
		//CreneauxEffectues = 0 ;																// on remet le compteur à 0
		//NoteSuivante = TRUE ;
	//}
}


/* INITIALISATION DU TIMER 1 : permet de jouer la musique en intérruption */
void InitTimer1(){
	TIM_TIMERCFG_Type timer1 ; 													// Déclaration de la variable myconfig
	
	timer1.PrescaleOption = TIM_PRESCALE_USVAL ;					// configuration du registre PR -> valeur en microseconde
	timer1.PrescaleValue = 1	; 													// Précision à la microseconde
	
	TIM_Init(LPC_TIM1, TIM_TIMER_MODE, &timer1) ;				// configuration du Timer
	
	/* CONFIGURATION DE LA VARIABLE timermatch */
	timer1match.MatchChannel = 1 ;
	timer1match.ResetOnMatch = ENABLE ;									// Reset sur le match autorisé
	timer1match.StopOnMatch = DISABLE ;									// Stop sur le match non autorisé
	timer1match.IntOnMatch = ENABLE ;
	//timer1match.MatchValue = marioDuree[0] ;	// valeur du match
	timer1match.ExtMatchOutputType = 0 ;
	
	TIM_ConfigMatch(LPC_TIM1, &timer1match) ;						// Configuration du match
	TIM_ResetCounter(LPC_TIM1);   	 											// On reset le timer	 
	
	NVIC_EnableIRQ(TIMER1_IRQn) ; 												// Autorisation des interruptions pour le timer0
	
	TIM_Cmd(LPC_TIM1, ENABLE) ; 													// Démarrage du Timer
}



/* ROUTINE D'INTERRUPTION DU TIMER1 */ 
void TIMER1_IRQHandler(){	
	
	timer1match.MatchValue = 100000;//marioDuree[NoteFaite] ;
	TIM_ConfigMatch(LPC_TIM1,&timer1match);
  TIM_ResetCounter(LPC_TIM1);   	 											// On reset le timer	 
	TIM_Cmd(LPC_TIM1, ENABLE);   	 												// On allume le timer 
	
	Flag = !Flag;
	if(Flag)
	{
		JouerUneNote(2*marioTheme[0],0);
	}
	else
	{
		JouerUneNote(2*marioTheme[5],0);
	}
	
	/*JouerUneNote(marioTheme[NoteFaite], marioDuree[NoteFaite]) ;
	NoteFaite = NoteFaite + 1 ;									// on incremente le compteur de note
	if(NoteFaite > 309){
		NoteFaite = 0 ;														// on réinitialise le compteur
	}
	*/
	TIM_ClearIntPending(LPC_TIM1,TIM_MR1_INT) ; 						// Acquittement 
}




// TO DO 
// faire tourner la musique en boucle
// changer la musique en fonction des actions : faire un bruit quand le joueur se déplace et mettre un son special pour les défaites
// si appuie alors on rajoute un son sur la musique du fond