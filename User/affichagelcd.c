#include "touch/ili_lcd_general.h"
#include "touch/lcd_api.h"
#include "touch/touch_panel.h"
#include "affichagelcd.h"
#include "global.h"
#include "images.h"

SORT Historique[Longueur_Historique]; // Historique des sorts lancées actuellement à l'écran;
SORT SORT_NULL = {0, 0, 0};			  // Sort nul

unsigned short COLORS[4] = {COLOR_1, COLOR_2, COLOR_3, COLOR_4}; // Couleurs de l'écran LCD
char final[16];


		
void init_Historique(SORT *Historique)
{
	int i;
	for (i = 0; i < Longueur_Historique; i++)
	{
		Historique[i] = SORT_NULL;
	}
}

char SORT_eq(SORT a, SORT b)
{
	return (a.id == b.id && a.hauteur == b.hauteur && a.position == b.position);
}

void ajout_Historique(char id, char position)
{
	int i;
	for (i = 0; i < Longueur_Historique; i++)
	{
		if (SORT_eq(Historique[i], SORT_NULL))
		{
			Historique[i].id = id;
			Historique[i].hauteur = 0;
			Historique[i].position = position;
		}
	}
}

unsigned char packValues(unsigned char val1, unsigned char val2, unsigned char val3, unsigned char val4)
{
	return (val1 << 6) | (val2 << 4) | (val3 << 2) | val4;
}

void unpackValues(unsigned char packedValue, unsigned char *val, char pos) {
    *val = (packedValue >> (8 - pos * 2)) & 0x03;
}

char inverser_bits(char entree)
{
	return ((entree & (3 << 4)) >> 2) | ((entree & (3 << 2)) << 2) | (entree >> 6) | (entree << 6);
}

char est_dans_ecran(int x, int y)
{
	return ((x >= 0 && x < 240) && (y >= 0 && y < 320));
}

void effacer_buffer()
{
	int i;
	char color = packValues(backgroundColor, backgroundColor, backgroundColor, backgroundColor);
	for (i = 0; i < (240 / 4) * 320; i++)
	{
		Frame_buffer[i] = color;
	}
}

void recuperer_tile(int N, SYM S)
{
	int M = (N / 30) * 480 + 2 * (N % 30);
	char k;
	int E;
	int K;
	
	for (k = 0; k < 16; k++)
	{
		if (S == 1)
		{
			final[k] = inverser_bits(image_data_Tile_map_lois[M + 60 * (k / 2) + ((k+1) % 2)]);
			final[k + 1] = inverser_bits(image_data_Tile_map_lois[M + 60 * (k / 2) + (k % 2)]);
		}
		else if (S == 2)
		{
			K = (15-k);
			E =  K - (K%2) + (K+1)%2;
			final[k] = image_data_Tile_map_lois[M + 60 * (E / 2) + (E % 2)];
		}
		else
		{
			final[k] = image_data_Tile_map_lois[M + 60 * (k / 2) + (k % 2)];
		}
	}
}

void dessiner_sprite_george(SPRITE S, int X, int Y, Bool wrap)
{
	int h, w, wrappedX, wrappedY, W, H;
	char pos, remainder, shift;
	unsigned char color;
	unsigned int frameIndex;

	int i, j;
	int index_spacecraft_tile;
	char number_tile;
	char sym;

	for (j = 0; j < S.tile_hauteur; j++)
	{
		for (i = 0; i < S.tile_largeur; i++)
		{
			index_spacecraft_tile = i + j * S.tile_largeur;
			number_tile = S.sprite_tiles[index_spacecraft_tile];
			sym = S.sym_tiles[index_spacecraft_tile];
			recuperer_tile(number_tile, sym);
			
			for (h = 0; h < 8; h++)
			{
				
				for (w = 0; w < 8; w++)
				{
					W = w;
					H = h;

					wrappedX = (wrap == TRUE) ? ((X + W+(i*8)) % screenWidth < 0) ? screenWidth + (X + W+(i*8)) % screenWidth : (X + W+(i*8)) % screenWidth : X + W +(i*8);
					wrappedY = (wrap == TRUE) ? ((Y + H+(j*8)) % screenHeight < 0) ? screenHeight + (Y + H+(j*8)) % screenHeight : (Y + H+(j*8)) % screenHeight : Y + H +(j*8);

					if (wrap || est_dans_ecran(wrappedX, wrappedY))
					{
						int pixelIndex = (w + h * 8) / 4;

						frameIndex = (wrappedY * screenWidth + wrappedX) / 4;
						remainder = W % 4;
						// pos = (sym == 2) ? (remainder == 0 ? 4 : (remainder == 1 ? 3 : (remainder == 2 ? 2 : 1)))
						// 				 : (remainder == 0 ? 1 : (remainder == 1 ? 2 : (remainder == 2 ? 3 : 4)));
						pos = (remainder == 0 ? 1 : (remainder == 1 ? 2 : (remainder == 2 ? 3 : 4)));

						unpackValues(final[pixelIndex], &color, pos);
						if (color != 3)
						{
							shift = 6 - (wrappedX % 4) * 2;
							Frame_buffer[frameIndex] = (Frame_buffer[frameIndex] & ~(0x03 << shift)) | (color << shift);
						}
					}
				}
			}
		}
	}

	
}







void dessiner_tile_in_memory(int X, int Y)
{
	int D = (60 * Y) + (X / 4);
	char k;
	unsigned char shift;
	unsigned char mask;
	unsigned char value;

	switch (X % 4)
	{
		case 0:
			for (k = 0; k < 8; k++)
			{
				Frame_buffer[D + 60 * k] = final[2 * k];
				Frame_buffer[D + 60 * k + 1] = final[2 * k + 1];
			}
			break;
		case 1:
			for (k = 0; k < 8; k++)
			{
				shift = (k % 2 == 0) ? 6 : 0;
				mask = (k % 2 == 0) ? 0x03 : 0xC0;
				value = (final[k * 2] >> shift) | (final[k * 2 + 1] << (8 - shift));
				Frame_buffer[D + k * 60] = (Frame_buffer[D + k * 60] & ~mask) | value;
			}
			break;
		case 2:
			for (k = 0; k < 8; k++)
			{
				shift = (k % 2 == 0) ? 4 : 2;
				mask = (k % 2 == 0) ? 0x0F : 0xF0;
				value = (final[k * 2] >> shift) | (final[k * 2 + 1] << (8 - shift));
				Frame_buffer[D + k * 60] = (Frame_buffer[D + k * 60] & ~mask) | value;
			}
			break;
		case 3:
			for (k = 0; k < 8; k++)
			{
				shift = (k % 2 == 0) ? 2 : 4;
				mask = (k % 2 == 0) ? 0x3F : 0xC0;
				value = (final[k * 2] >> shift) | (final[k * 2 + 1] << (8 - shift));
				Frame_buffer[D + k * 60] = (Frame_buffer[D + k * 60] & ~mask) | value;
			}
			break;
		default:
			break;
	}
}
void dessiner_tile(int X, int Y, int N, SYM S)
{
	recuperer_tile(N, S);
	dessiner_tile_in_memory(X, Y);
}




// void dessiner_background(){
//	int h,w;
//	for (h = 0; h < 320/8;h++){
//		for (w = 0; w < 240/8;w++){
//			dessiner_tile(w*8,h*8,background[w+h*240/8],background_sym[w+h*240/8]);
//		}
//	}
// }

void charger_GRAM()
{
	int h, w;
	int i;
	unsigned char var1;
	unsigned char var2;
	unsigned char var3;
	unsigned char var4;
	for (h = 0; h < 320; h++)
	{
		for (w = 0; w < 240 / 4; w++)
		{
			unpackValues(Frame_buffer[w + h * 240 / 4], &var1, 1);
			unpackValues(Frame_buffer[w + h * 240 / 4], &var2, 2);
			unpackValues(Frame_buffer[w + h * 240 / 4], &var3, 3);
			unpackValues(Frame_buffer[w + h * 240 / 4], &var4, 4);
			write_data(COLORS[var1]);
			write_data(COLORS[var2]);
			write_data(COLORS[var3]);
			write_data(COLORS[var4]);
		}
	}
}

void afficher_tilemap()
{
	int h, w;
	int N;
	for (h = 0; h < 320 / 8; h++)
	{
		for (w = 0; w < 240 / 8; w++)
		{
			N = w + h * 30;
			dessiner_tile(w * 8, h * 8, N, 0);
		}
	}
}
	
void dessiner_george(int X, int Y,int i){
	if (i <= 2) {
		dessiner_sprite_george(spacecraft_frame_1,X,Y,TRUE);
	}
	else if (i <= 5 && i > 2) {
		dessiner_sprite_george(spacecraft_frame_2,X,Y+1,TRUE);
	}
	else if (i <= 8 && i > 5) {
		dessiner_sprite_george(spacecraft_frame_3,X,Y+1,TRUE);
	}
	else if (i <= 11 && i > 8) {
		dessiner_sprite_george(spacecraft_frame_4,X,Y-1,TRUE);
	}
	else if (i <= 14 && i > 11) {
		dessiner_sprite_george(spacecraft_frame_5,X,Y-1,TRUE);
	}
}

void dessiner_vaisseau(int X,int Y){
	dessiner_sprite_george(Champ_meteorites,X,Y,TRUE);
	dessiner_sprite_george(Sombronces,X+100,Y,TRUE);
}
