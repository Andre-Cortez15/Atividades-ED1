#ifndef RECURSOS_H
#define RECURSOS_H

#include "tipos.h"

extern InfoSkin catalogoSkins[NUM_SKINS_LOJA];

extern Texture2D texFundo;
extern Texture2D texPlataforma;
extern Texture2D texObstaculo;
extern Texture2D texSkins[NUM_SKINS_LOJA];

void carregarRecursos(void);
void descarregarRecursos(void);

#endif
