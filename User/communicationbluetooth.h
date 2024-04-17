/*
#ifndef _BLUETOOTH_H
#define _BLUETOOTH_H
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//Inclusion des fichiers nécessaires au bluetooth

#include "lpc17xx_uart.h"	// UART pour le bluetooth

//#include "lpc17xx_pinsel.h"

#include "touch\lcd_api.h"	// Pour écrire sur l'écran 
#include "touch\ili_lcd_general.h"
#include "affichagelcd.h"
#include "touch\touch_panel.h"


#include "GestionMana.h"	// Gestion du mana (Diminution et Affichage ici)


#define BUFFER_SIZE 64 // taille max du buffer de réception du message
#define UART3_BAUD_RATE 38400


// Récupération des variables déclarées dans globaldec.h
extern int messagebluetooth;
extern char MessageRecu;
extern int mana;

// Fonctions de communicationbluetooth.c
void InitialisationBluetooth(void);
void UART0_IRQHandler(void); 
void InterruptionBluetooth(void);

//#endif