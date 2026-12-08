#ifndef SAVE_H
#define SAVE_H

#include <stddef.h>
#include "tipos.h"

void carregarDados(DadosSave *dados);
void salvarDados(const DadosSave *dados);

void ordenarRanking(Recorde *recordes, int n);
int buscarPosicaoRanking(const Recorde *recordes, int n, int moedas, float tempo);

/* Insere (se merecer) o resultado da partida no Top 5 e reordena. */
void registrarRecorde(DadosSave *dados, int moedas, float tempoVivo);

void formatarTempo(float totalSegundos, char *buffer, size_t tamanhoBuffer);

#endif
