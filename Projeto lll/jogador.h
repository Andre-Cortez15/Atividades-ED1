#ifndef JOGADOR_H
#define JOGADOR_H

/*
 * jogador.h - estado inicial do personagem e fisica (movimento, pulo, colisoes).
 */

#include "tipos.h"
#include "lista.h"

void inicializarPersonagem(Personagem *p, int skinID);

/* Atualiza um quadro de fisica. Retorna 1 se o jogador encostou em um obstaculo, 0 caso contrario. */
int atualizarFisica(Personagem *p, ListaPlataformas *plataformas, float dt, ConfigDificuldade cfg);

/*
 * Tira um coracao do jogador e toca o som correspondente:
 *   - ainda tem coracoes: toca SOM_MORTE, o personagem renasce no meio da tela e retorna 1;
 *   - acabaram os coracoes: toca SOM_MORTE_FINAL e retorna 0 (game over).
 */
int perderVida(Personagem *p, ConfigDificuldade cfg);

#endif
