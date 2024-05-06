#include "timer_kivabien.h"
#include "lpc17xx_timer.h"
#include "lpc_types.h"
#include "LPC17xx.h"
#include "core_cm3.h"
#include "global.h" // fichier contenant toutes les déclarations de variables globales

void initialisation_timer(){
  TIM_TIMERCFG_Type maconfig;
  TIM_MATCHCFG_Type maconfigmatch;

	Flag_affichage = FALSE;
	
	// Gestion du timer 0 pour les capteurs
  maconfig.PrescaleOption = TIM_PRESCALE_USVAL;
  maconfig.PrescaleValue = 1000;
  TIM_Init(LPC_TIM0, TIM_TIMER_MODE, &maconfig);

  maconfigmatch.MatchChannel = 0;
  maconfigmatch.IntOnMatch = ENABLE;
  maconfigmatch.StopOnMatch = DISABLE;
  maconfigmatch.ResetOnMatch = ENABLE;
  maconfigmatch.ExtMatchOutputType = TIM_EXTMATCH_NOTHING;
  maconfigmatch.MatchValue = 9;
  TIM_ConfigMatch(LPC_TIM0, &maconfigmatch);

  NVIC_EnableIRQ(TIMER0_IRQn);
  TIM_Cmd(LPC_TIM0, ENABLE);
	
	// Gestion du timer 1 pour le mana et la vitesse de défilement
	TIM_Init(LPC_TIM1, TIM_TIMER_MODE, &maconfig);
	
	maconfigmatch.MatchChannel = 0;
	maconfigmatch.MatchValue = 199;
	TIM_ConfigMatch(LPC_TIM1, &maconfigmatch);
	
	maconfigmatch.MatchChannel = 1;
	maconfigmatch.ResetOnMatch = DISABLE;
	maconfigmatch.MatchValue = (9+compteur_tour)*iterateur_deplacement_bloc;
	TIM_ConfigMatch(LPC_TIM1, &maconfigmatch);
	
	NVIC_EnableIRQ(TIMER1_IRQn);
  TIM_Cmd(LPC_TIM1, ENABLE);
}

void TIMER0_IRQHandler(){
  Flag_capteur = TRUE;
	TIM_ClearIntPending(LPC_TIM0, TIM_MR0_INT);
}

void TIMER1_IRQHandler(){
	if(TIM_GetIntStatus(LPC_TIM1,TIM_MR0_INT) == SET){
	  mana = mana +1;
		iterateur_deplacement_bloc = 1;
	  TIM_ClearIntPending(LPC_TIM1, TIM_MR0_INT);
	}
	if(TIM_GetIntStatus(LPC_TIM1,TIM_MR1_INT) == SET){
	  iterateur_deplacement_bloc++;
		Flag_affichage = TRUE;
		TIM_ClearIntPending(LPC_TIM1, TIM_MR1_INT);
	}
}