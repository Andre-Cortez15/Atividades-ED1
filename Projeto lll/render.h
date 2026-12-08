#ifndef RENDER_H
#define RENDER_H

/*
 * render.h - todas as funcoes de desenho (cena do jogo e telas de menu).
 */

#include "tipos.h"
#include "lista.h"

void desenharFundo(void);

void desenharSkin(int skinID, Rectangle destino, Color tinta);
void desenharCoracao(int x, int y, int escala, int cheio);
void desenharObstaculo(float centroX, float baseY, int quadro);

void desenharCenaJogo(const Personagem *jogador, const ListaPlataformas *plataformas, int partidaIniciada);
void desenharTelaJogando(const Personagem *jogador, const ListaPlataformas *plataformas, int partidaIniciada);

void desenharMenuPrincipal(int opcao, int moedasTotais);
void desenharMenuDificuldade(int opcao);
void desenharManual(void);
void desenharLoja(const DadosSave *dados, int opcao);
void desenharRanking(const DadosSave *dados);
void desenharPausa(const Personagem *jogador, const ListaPlataformas *plataformas, int partidaIniciada, int opcao);
void desenharGameOver(const Personagem *jogador, float temporizador);

#endif
