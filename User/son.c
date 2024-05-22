/*===========================================================================================================================*/
/* INCLUSION DES FICHIERS UTILES */
/*===========================================================================================================================*/

#include "lpc17xx_gpio.h"
#include "lpc17xx_timer.h"
#include "global.h"
#include "son.h"
#include "notes.h"

/*===========================================================================================================================*/
// D�claration des variables
/*===========================================================================================================================*/

Bool FlagTimer = FALSE ;															// �tat du timer							
int NoteFaite = 0;


TIM_MATCHCFG_Type speakermatch ; 											// D�claration de la variable speakermatch
TIM_MATCHCFG_Type timer1match ; 											// D�claration de la variable timer1match

int i =0;;

double powerOfTwo(double exponent) {
    double result = 1.0;
    int wholePart = (int)exponent;
    double fractionalPart = exponent - wholePart;
    double base, term, sum, termPower;
		int i;
    if (exponent == 0) return 1.0; // 2^0 is 1
    if (exponent < 0) return 1.0 / powerOfTwo(-exponent); // Negative exponent

    // Calculate 2^wholePart
    base = 2.0;
    while (wholePart > 0) {
        if (wholePart % 2 == 1) result *= base;
        base *= base;
        wholePart /= 2;
    }

    // Calculate 2^fractionalPart using approximation
    if (fractionalPart > 0) {
        // Using Taylor series approximation for 2^x (x < 1)
        term = fractionalPart * 0.69314718056; // ln(2) ≈ 0.69314718056
        sum = 1.0 + term;
        termPower = term;
        for (i = 2; i < 10; ++i) { // Taking 10 terms for approximation
            termPower *= term / i;
            sum += termPower;
        }
        result *= sum;
    }

    return result;
}


// Function to convert MIDI note number to frequency without using pow
double midiNoteToFrequency(int midi_note)
{
	return 440.0 * powerOfTwo((midi_note - 69) / 12.0);
}


/*===========================================================================================================================*/
/* PROGRAMMATION DU SPEAKER POUR LA MUSIQUE DE FOND (TIMER0) */
/*===========================================================================================================================*/

void InitSpeaker(){
	TIM_TIMERCFG_Type speaker ; 													// D�claration de la variable myconfig
	vitesse_musique = 1;
	
	GPIO_SetDir(0, 1<<26, 1);															// on met le speaker en sortie
	speaker.PrescaleOption = TIM_PRESCALE_USVAL ;					// configuration du registre PR -> valeur en microseconde
	speaker.PrescaleValue = 1	; 													// Pr�cision � la microseconde
	
	TIM_Init(LPC_TIM0, TIM_TIMER_MODE, &speaker) ;				// configuration du Timer
	
	/* CONFIGURATION DE LA VARIABLE speakermatch */
	speakermatch.MatchChannel = 0 ;
	speakermatch.ResetOnMatch = ENABLE ;									// Reset sur le match autoris�
	speakermatch.StopOnMatch = DISABLE ;									// Stop sur le match non autoris�
	speakermatch.IntOnMatch = ENABLE ;
	speakermatch.MatchValue = 10 ;												// valeur du match
	speakermatch.ExtMatchOutputType = 0 ;
	
	TIM_ConfigMatch(LPC_TIM0, &speakermatch) ;						// Configuration du match
	
	NVIC_EnableIRQ(TIMER0_IRQn) ; 												// Autorisation des interruptions pour le timer0
	
	TIM_Cmd(LPC_TIM0, ENABLE) ; 													// D�marrage du Timer
}

/*===========================================================================================================================*/
/* ROUTINE D'INTERRUPTION DU TIMER0 */ 
/*===========================================================================================================================*/

void TIMER0_IRQHandler(){																// Nom de fonction � respecter sinon pas d'int�rruption possible
	
	if(!FlagTimer){
		GPIO_SetValue(0, 1 << 26) ;
		FlagTimer = TRUE ;
	}
	else {
		GPIO_ClearValue(0, 1 << 26) ;
		FlagTimer = FALSE ;
	}
	
	TIM_ClearIntPending(LPC_TIM0,TIM_MR0_INT) ; 						// Acquittement (sinon interruption bizarre : non respect des 10ms)
}

/*===========================================================================================================================*/
/* PROCEDURE POUR JOUER UNE NOTE EN UTILISANT LE MATCH DU TIMER0 */
/*===========================================================================================================================*/

void JouerUneNote(float f){

   	speakermatch.MatchValue = (int)((1/f)*1000000);				// jouer la note en mettant le timer dans la bonne unit� 
	
		TIM_ConfigMatch(LPC_TIM0,&speakermatch);
   	TIM_ResetCounter(LPC_TIM0);   	 											// On reset le timer	 
		TIM_Cmd(LPC_TIM0, ENABLE);   	 												// On allume le timer 	
}

/*===========================================================================================================================*/
/* INITIALISATION DU TIMER 1 : permet de jouer la musique en int�rruption */
/*===========================================================================================================================*/

void InitTimer1(){
	TIM_TIMERCFG_Type timer1 ; 														// D�claration de la variable timer1
	
	timer1.PrescaleOption = TIM_PRESCALE_USVAL ;					// configuration du registre PR -> valeur en microseconde
	timer1.PrescaleValue = 1	; 													// Pr�cision � la microseconde
	
	TIM_Init(LPC_TIM1, TIM_TIMER_MODE, &timer1) ;					// configuration du Timer
	
	/* CONFIGURATION DE LA VARIABLE timermatch */
	timer1match.MatchChannel = 1 ;
	timer1match.ResetOnMatch = ENABLE ;										// Reset sur le match autoris�
	timer1match.StopOnMatch = DISABLE ;										// Stop sur le match non autoris�
	timer1match.IntOnMatch = ENABLE ;
	timer1match.MatchValue = FTL_music[1];							// valeur du match
	timer1match.ExtMatchOutputType = 0 ;
	
	TIM_ConfigMatch(LPC_TIM1, &timer1match) ;							// Configuration du match
	TIM_ResetCounter(LPC_TIM1);   	 											// On reset le timer	 
	
	NVIC_EnableIRQ(TIMER1_IRQn) ; 												// Autorisation des interruptions pour le timer0
	
	TIM_Cmd(LPC_TIM1, ENABLE) ; 													// D�marrage du Timer
}


/*===========================================================================================================================*/
/* ROUTINE D'INTERRUPTION DU TIMER1 */ 
/*===========================================================================================================================*/

void TIMER1_IRQHandler(){
	if(1){
		timer1match.MatchValue = vitesse_musique*1.0*1000*FTL_music[NoteFaite+1] ; 
		TIM_ConfigMatch(LPC_TIM1,&timer1match);
		TIM_ResetCounter(LPC_TIM1);   	 											// On reset le timer	 
		TIM_Cmd(LPC_TIM1, ENABLE);   	 												// On allume le timer 
	
		JouerUneNote(4*midiNoteToFrequency(FTL_music[NoteFaite]));
			
		NoteFaite = NoteFaite + 2 ; 
		if(NoteFaite > 511){
			NoteFaite = 0 ;					// on r�initialise le compteur
		}
	}
	TIM_ClearIntPending(LPC_TIM1,TIM_MR1_INT) ; 							// Acquittement 
}



