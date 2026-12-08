#ifndef OBSTACULO_H
#define OBSTACULO_H

/*
 * obstaculo.h - animacao (luva que sai da plataforma) e colisao dos obstaculos.
 */

#include "tipos.h"

typedef struct {
    int x, y, w, h;
    int caixaX;
} QuadroObst;

#define NUM_QUADROS_OBST 8
extern const QuadroObst quadrosObst[NUM_QUADROS_OBST];

int quadroObstaculo(const Plataforma *p);
void atualizarObstaculo(Plataforma *p, Rectangle recJogador, float dt);
int obstaculoColide(const Plataforma *p, Rectangle recJogador);

#endif
