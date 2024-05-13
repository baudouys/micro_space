#include "lpc17xx_timer.h"


void Initialisation_Timer(){
	
	TIM_TIMERCFG_Type myconfig ;	//Variables en 3eme parametre de tim_init
	
	TIM_MATCHCFG_Type myconfigmatch ;
	
	myconfig.PrescaleOption = TIM_PRESCALE_USVAL ;
	myconfig.PrescaleValue = 50 ;
		
	TIM_Init(LPC_TIM2, TIM_TIMER_MODE, &myconfig) ;	//Parametres lpc_timer.c ligne 276
	
	
	myconfigmatch.MatchChannel = 0 ;
	myconfigmatch.ResetOnMatch = ENABLE ;
	myconfigmatch.StopOnMatch = DISABLE ;
	myconfigmatch.IntOnMatch = ENABLE ;
	myconfigmatch.MatchValue = 50 ;
	myconfigmatch.ExtMatchOutputType = 0 ;
	
	TIM_ConfigMatch(LPC_TIM2, &myconfigmatch) ;
	
	NVIC_EnableIRQ(TIMER2_IRQn);
	
	TIM_Cmd(LPC_TIM2, ENABLE);	//Go Timer2
	
}



void TIMER2_IRQHandler(){
	//surtout pas changer l'etat de la led, uniquement mettre un flag a 0

	TIM_ClearIntPending(LPC_TIM2, TIM_MR0_INT);
}