#include "touch/ili_lcd_general.h"
#include "touch/lcd_api.h"
#include "touch/touch_panel.h"
#include "affichagelcd.h"
#include "global.h"
#include "images.h"

SORT Historique[Longueur_Historique]; // Historique des sorts lancées actuellement à l'écran;
SORT SORT_NULL = {0, 0, 0};			  // Sort nul

unsigned short COLORS[4] = {COLOR_1, COLOR_2, COLOR_3, COLOR_4}; // Couleurs de l'écran LCD

// Images à afficher sur l'écran LCD (images.h) :
const tImage Sprite0002 = {image_data_Sprite002, 32, 32};
const tImage spacecraft = { image_data_spacecraft, 28, 49};
const tImage tile_test = {image_data_tile_test,8,8};

void init_Historique(SORT *Historique){
	int i;
	for (i = 0; i < Longueur_Historique; i++)
	{
		Historique[i] = SORT_NULL;
	}
}

char SORT_eq(SORT a, SORT b){
	return (a.id == b.id && a.hauteur == b.hauteur && a.position == b.position);
}

void ajout_Historique(char id, char position){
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

char est_dans_ecran(int x, int y){
	return ((x >= 0 && x < 240) && (y >= 0 && y < 320));
}


void clean_buffer(){
	int i;
	for (i = 0; i < (240 / 4) * 320; i++)
	{
		Frame_buffer[i] = packValues(backgroundColor,backgroundColor,backgroundColor,backgroundColor);
	}
}

void effacer_sprite(tImage image, int X, int Y, Bool wrap, char sym) {
    int h, w, wrappedX, wrappedY, W, H;
    char pos;
		unsigned char color;
    unsigned int frameIndex, remainder, shift;
    for (h = 0; h < image.height; h++) {
        for (w = 0; w < image.width; w++) {
            W = (sym == 2) ? image.width - 1 - w : w;
            H = (sym == 1) ? image.height - 1 - h : h;

            wrappedX = (X + W) % screenWidth;
            wrappedY = (Y + H) % screenHeight;
            wrappedX = (wrappedX < 0) ? screenWidth + wrappedX : wrappedX;
            wrappedY = (wrappedY < 0) ? screenHeight + wrappedY : wrappedY;

            if (wrap || (wrappedX >= 0 && wrappedX < screenWidth && wrappedY >= 0 && wrappedY < screenHeight)) {
                int pixelIndex = (w + h * image.width) / 4;
            
                frameIndex = (wrappedY * screenWidth + wrappedX) / 4;
                remainder = W % 4;
                pos = (sym == 2) ? (remainder == 0 ? 4 : (remainder == 1 ? 3 : (remainder == 2 ? 2 : 1))) 
                                   : (remainder == 0 ? 1 : (remainder == 1 ? 2 : (remainder == 2 ? 3 : 4)));
                
                shift = 6 - (wrappedX % 4) * 2;
                Frame_buffer[frameIndex] = (Frame_buffer[frameIndex] | (0x03 << shift));
              
                
            }
        }
    }
}



void dessiner_tile(char X, char Y){
	int h,w;
	for (h = 0; h < 8; h++){
		for (w = 0; w < 2; w++){
			Frame_buffer[w+(2*X)+(h+(8*Y))*60] = image_data_tile_test[(w%2)+(h%8)*2];
		
		}
	}
}


// dessiner_sprite : Dessine un sprite sur l'écran avec possibilité de symétrie et de wrapping.
void dessiner_sprite(tImage image, int X, int Y, Bool wrap, char sym) {
    int h, w, wrappedX, wrappedY, W, H;
    char pos;
		unsigned char color;
    unsigned int frameIndex, remainder, shift;
    for (h = 0; h < image.height; h++) {
        for (w = 0; w < image.width; w++) {
            W = (sym == 2) ? image.width - 1 - w : w;
            H = (sym == 1) ? image.height - 1 - h : h;

            wrappedX = (X + W) % screenWidth;
            wrappedY = (Y + H) % screenHeight;
            wrappedX = (wrappedX < 0) ? screenWidth + wrappedX : wrappedX;
            wrappedY = (wrappedY < 0) ? screenHeight + wrappedY : wrappedY;

            if (wrap || (wrappedX >= 0 && wrappedX < screenWidth && wrappedY >= 0 && wrappedY < screenHeight)) {
                int pixelIndex = (w + h * image.width) / 4;
            
                frameIndex = (wrappedY * screenWidth + wrappedX) / 4;
                remainder = W % 4;
                pos = (sym == 2) ? (remainder == 0 ? 4 : (remainder == 1 ? 3 : (remainder == 2 ? 2 : 1))) 
                                   : (remainder == 0 ? 1 : (remainder == 1 ? 2 : (remainder == 2 ? 3 : 4)));
								unpackValues(image.data[pixelIndex],&color,pos);
                if (color != backgroundColor) {
                    shift = 6 - (wrappedX % 4) * 2;
                    Frame_buffer[frameIndex] = (Frame_buffer[frameIndex] & ~(0x03 << shift)) | (color << shift);
                }
            }
        }
    }
}








unsigned char packValues(unsigned char val1, unsigned char val2, unsigned char val3, unsigned char val4){
	return (val1 << 6) | (val2 << 4) | (val3 << 2) | val4;
}

void unpackValues(unsigned char packedValue, unsigned char *val, char pos){
	switch (pos){
		case 1 : 
			*val = (packedValue >> 6) & 0x03;
			break;
		case 2 :
			*val = (packedValue >> 4) & 0x03;
			break;
		case 3 :
			*val = (packedValue >> 2) & 0x03;
			break;
		case 4 :
			*val = packedValue & 0x03;
			break;
	}
}


void load_GRAM(){
	int h,w;
	int i;
	unsigned char var1;
	unsigned char var2;
	unsigned char var3;
	unsigned char var4;
	for (h = 0; h < 320; h++){
		for (w = 0; w < 240/4; w++)
		{
			unpackValues(Frame_buffer[w+h*240/4],&var1,1);
			unpackValues(Frame_buffer[w+h*240/4],&var2,2);
			unpackValues(Frame_buffer[w+h*240/4],&var3,3);
			unpackValues(Frame_buffer[w+h*240/4],&var4,4);
			write_data(COLORS[var1]);
			write_data(COLORS[var2]);
			write_data(COLORS[var3]);
			write_data(COLORS[var4]);
		}
	}
}

void dessiner_test(int X, int Y,char sym){
	dessiner_sprite(spacecraft,X,Y,1,sym);
}
