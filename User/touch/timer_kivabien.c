#include "timer_kivabien.h"
#include "lpc17xx_timer.h"
#include "lpc_types.h"
#include "LPC17xx.h"
#include "core_cm3.h"
#include "global.h" // fichier contenant toutes les déclarations de variables globales

#define MATCH21 *(uint32_t *)0x4009001C // Pointeur vers le registre qui contient la valeur de match du timer 2 match channel 1
#define MATCH30 *(uint32_t *)0x40004024 // Pointeur vers le registre qui contient la valeur de match du timer 3 match channel 0

void initialisation_timer(){
  TIM_TIMERCFG_Type maconfig;
  TIM_MATCHCFG_Type maconfigmatch;

	Flag_capteur = FALSE;
	Flag_affichage = FALSE;
	Flag_mana = FALSE;
	incrementeur_capteur_mana = 1;
	vitesse_defilement = 2;
	vitesse_augmenter = FALSE;
	
	// Gestion du timer 2 pour les capteurs et le mana
  maconfig.PrescaleOption = TIM_PRESCALE_USVAL; // Décompte du temps en microsecondes
  maconfig.PrescaleValue = 1000; // Valeur de 1000 pour un décompte du temps en millisecondes
  TIM_Init(LPC_TIM2, TIM_TIMER_MODE, &maconfig);

  maconfigmatch.MatchChannel = 0;
  maconfigmatch.IntOnMatch = ENABLE;
  maconfigmatch.StopOnMatch = DISABLE;
  maconfigmatch.ResetOnMatch = ENABLE;
  maconfigmatch.ExtMatchOutputType = TIM_EXTMATCH_NOTHING;
  maconfigmatch.MatchValue = 300;
  TIM_ConfigMatch(LPC_TIM2, &maconfigmatch);
	
	maconfigmatch.MatchChannel = 1;
	maconfigmatch.ResetOnMatch = DISABLE;
	maconfigmatch.MatchValue = 30;
	TIM_ConfigMatch(LPC_TIM2, &maconfigmatch);

  NVIC_EnableIRQ(TIMER2_IRQn);
  TIM_Cmd(LPC_TIM2, ENABLE);
	
	// Gestion du timer 3 pour la vitesse de défilement
	TIM_Init(LPC_TIM3, TIM_TIMER_MODE, &maconfig);
	
	maconfigmatch.MatchChannel = 0;
  maconfigmatch.ResetOnMatch = ENABLE;
  maconfigmatch.MatchValue = 15*vitesse_defilement;
	TIM_ConfigMatch(LPC_TIM3, &maconfigmatch);
	
	NVIC_EnableIRQ(TIMER3_IRQn);
  TIM_Cmd(LPC_TIM3, ENABLE);
}

void TIMER2_IRQHandler(){
	if(TIM_GetIntStatus(LPC_TIM2,TIM_MR1_INT) == SET){
	  Flag_capteur = TRUE;
		incrementeur_capteur_mana ++;
		MATCH21 = 30*incrementeur_capteur_mana;
		TIM_ClearIntPending(LPC_TIM2, TIM_MR1_INT);
	}
	if(TIM_GetIntStatus(LPC_TIM2,TIM_MR0_INT) == SET){
	  if(mana <25){
		  mana++;
		}
		Flag_mana = TRUE;
		incrementeur_capteur_mana = 1;
		MATCH21 = 30*incrementeur_capteur_mana;
		TIM_ClearIntPending(LPC_TIM2, TIM_MR0_INT);
	}
}

void TIMER3_IRQHandler(){
	Flag_affichage = TRUE;
	MATCH30 = 15*vitesse_defilement;
  TIM_ClearIntPending(LPC_TIM3, TIM_MR0_INT);
}