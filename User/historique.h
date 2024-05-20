#ifndef HISTORIQUE_H
#define HISTORIQUE_H

struct type_element_historique{unsigned char id_sort; int hauteur;};
typedef struct type_element_historique el_histo;

void init_histo(void);
void ajouter_histo(el_histo);
void maj(void);
void collision(void);

#endif
