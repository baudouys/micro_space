#include "lpc17xx_gpio.h"
#include "lpc17xx_timer.h"
 
// Définition des variables
Bool FlagTimer ;							// état du timer
Bool NoteSuivante = FALSE ;							
int Note ;
int NoteFaite ;
int Signal = 0 ;								// nombre de signaux à effectuer
int SignauxEffectues = 0 ;			// nombre de signaux effectués

TIM_MATCHCFG_Type speakermatch ; 											// Déclaration de la variable myconfigmatch
TIM_MATCHCFG_Type timer1match ; 											// Déclaration de la variable myconfigmatch

// Définition des fréquences et durées des notes de la musique
int marioTheme[] = {330, 330, 0, 330, 0, 294, 330, 0, 392, 0, 196, 262, 0, 196, 0, 220, 0, 233, 0, 262, 0, 0, 196, 
	0, 196, 262, 330, 0, 392, 0, 196, 262, 0, 196, 0, 220, 0, 233, 0, 330, 0, 220, 0, 220, 0, 294, 0, 247, 220, 0, 0, 196, 
	0, 196, 262, 330, 0, 392, 0, 196, 262, 0, 196, 0, 220, 0, 233, 0, 330, 0, 220, 0, 220, 0, 294, 0, 247, 262, 196, 196, 
	196, 262, 330, 392, 196, 262, 196, 262, 330, 392, 196, 0, 392, 196, 0, 294, 0, 247, 262, 196, 196, 196, 262, 330, 392, 
	196, 262, 196, 262, 330, 392, 196, 0, 392, 196, 0, 294, 0, 247, 330, 0, 330, 0, 330, 330, 0, 0, 330, 0, 330, 0, 294, 0, 
	0, 262, 0, 0, 220, 0, 0, 196, 0, 0, 330, 0, 330, 0, 330, 330, 0, 0, 330, 0, 330, 0, 294, 0, 0, 262, 0, 0, 220, 0, 0, 196, 0, 0};

int marioDuree[] = {250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 750, 250, 250, 750, 250, 250, 750, 250, 
	250, 750, 250, 250, 250, 250, 750, 250, 250, 250, 250, 250, 250, 250, 250, 250, 750, 250, 250, 750, 250, 250, 250, 250,
	750, 250, 250, 250, 250, 250, 250, 250, 250, 250, 750, 250, 250, 750, 250, 250, 250, 250, 750, 250, 250, 250, 250, 250, 
	250, 250, 250, 250, 750, 250, 250, 750, 250, 250, 250, 250, 750, 250, 250, 250, 250, 250, 250, 250, 250, 250, 750, 250, 
	250, 750, 250, 250, 250, 250, 750, 250, 250, 250, 250, 250, 250, 250, 250, 250, 750, 250, 250, 750, 250, 250, 250, 250, 
	750, 250, 250, 250, 250, 250, 250, 250, 250, 250, 750, 250, 250, 750, 250, 250, 250, 250, 750, 250, 250, 250, 250, 250, 
	250, 250, 250, 250, 750, 250, 250, 750, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250, 250};


/* PROGRAMMATION DU SPEAKER POUR LA MUSIQUE DE FOND */
void InitSpeaker(){
	TIM_TIMERCFG_Type speaker ; 													// Déclaration de la variable myconfig
	
	GPIO_SetDir(0, 1<<26, 1);																// on met le speaker en sortie
	speaker.PrescaleOption = TIM_PRESCALE_USVAL ;					// configuration du registre PR -> valeur en microseconde
	speaker.PrescaleValue = 1	; 													// Précision à la microseconde
	
	TIM_Init(LPC_TIM0, TIM_TIMER_MODE, &speaker) ;				// configuration du Timer
	
	/* CONFIGURATION DE LA VARIABLE speakermatch */
	speakermatch.MatchChannel = 0 ;
	speakermatch.ResetOnMatch = ENABLE ;									// Reset sur le match autorisé
	speakermatch.StopOnMatch = DISABLE ;									// Stop sur le match non autorisé
	speakermatch.IntOnMatch = ENABLE ;
	speakermatch.MatchValue = 100 ;												// valeur du match
	speakermatch.ExtMatchOutputType = 0 ;
	
	TIM_ConfigMatch(LPC_TIM0, &speakermatch) ;						// Configuration du match
	
	NVIC_EnableIRQ(TIMER0_IRQn) ; 												// Autorisation des interruptions pour le timer0
	
	//TIM_Cmd(LPC_TIM0, ENABLE) ; 													// Démarrage du Timer
	
}

/* ROUTINE D'INTERRUPTION DU TIMER */ 
void TIMER0_IRQHandler(){																// Nom de fonction à respecter sinon pas d'intérruption possible
	SignauxEffectues = SignauxEffectues + 1 ;							// on incremente le compteur
	
	if(!FlagTimer){
		GPIO_SetValue(0, 1 << 26) ;
		FlagTimer = TRUE ;
	}
	else {
		GPIO_ClearValue(0, 1 << 26) ;
		FlagTimer = FALSE ;
	}
	 if(Signal < SignauxEffectues){
		NoteSuivante = FALSE ;
	}
	
	TIM_ClearIntPending(LPC_TIM0,TIM_MR0_INT) ; 						// Acquittement (sinon interruption bizarre : non respect des 10ms)
	
}

void JouerUneNote(int f, int t){
	if(!NoteSuivante){
		
		
   	speakermatch.MatchValue = f ;   											 // On joue la note

   	TIM_ConfigMatch(LPC_TIM0,&speakermatch);
   	//TIM_ResetCounter(LPC_TIM0);   	 											// On reset le timer	 
		TIM_Cmd(LPC_TIM0, ENABLE);   	 												// On allume le timer 

   	Signal = f * t ;
		SignauxEffectues = 0 ;																// on remet le compteur à 0
   	NoteSuivante = TRUE ; 
	}
}

/* INITIALISATION DU TIMER 1 */
void InitTimer1(){
	TIM_TIMERCFG_Type timer1 ; 													// Déclaration de la variable myconfig
	
	timer1.PrescaleOption = TIM_PRESCALE_USVAL ;					// configuration du registre PR -> valeur en microseconde
	timer1.PrescaleValue = 1	; 													// Précision à la microseconde
	
	TIM_Init(LPC_TIM1, TIM_TIMER_MODE, &timer1) ;				// configuration du Timer
	
	/* CONFIGURATION DE LA VARIABLE timermatch */
	timer1match.MatchChannel = 0 ;
	timer1match.ResetOnMatch = ENABLE ;									// Reset sur le match autorisé
	timer1match.StopOnMatch = DISABLE ;									// Stop sur le match non autorisé
	timer1match.IntOnMatch = ENABLE ;
	timer1match.MatchValue = Note ;												// valeur du match
	timer1match.ExtMatchOutputType = 0 ;
	
	TIM_ConfigMatch(LPC_TIM1, &timer1match) ;						// Configuration du match
	
	NVIC_EnableIRQ(TIMER1_IRQn) ; 												// Autorisation des interruptions pour le timer0
}


/* ROUTINE D'INTERRUPTION DU TIMER1 */ 
void TIMER1_IRQHandler(){																
	JouerUneNote(marioTheme[Note], marioDuree[Note]) ;
	Note = Note + 1 ;							// on incremente le compteur
	
	TIM_ClearIntPending(LPC_TIM1,TIM_MR1_INT) ; 						// Acquittement (sinon interruption bizarre : non respect des 10ms)
	
}

//void JouerMusique(void)
//{
	//int i ; 
	//int j ;
	//for(i = 0 ; i < (sizeof(marioTheme) / sizeof(marioTheme[0])) ; i++)
	//{
		//JouerUneNote(marioTheme[i], marioDuree[i]) ;
			
		//for(j = 0 ; j < /*(marioDuree[i] * 1.30)*/200000 ; j++)
		//{
			 
		//}
	//}
//}

//void JouerMusique2(void){
	//Note = NoteFaite % sizeof(marioTheme) ;
	//if(!Note){
		//JouerUneNote(marioTheme[Note], marioDuree[Note]) ;
		//Note = Note + 1 ;
	//}
//}




// TO DO 
// faire tourner la musique en boucle
// changer la musique en fonction des actions : faire un bruit quand le joueur se déplace et mettre un son special pour les défaites
// si appuie alors on rajoute un son sur la musique du fond