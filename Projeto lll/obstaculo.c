#include <math.h>
#include "obstaculo.h"

const QuadroObst quadrosObst[NUM_QUADROS_OBST] = {
    {   6, 64, 32, 32, 0 },
    { 186, 60, 36, 36, 0 },
    { 231, 59, 37, 37, 0 },
    { 276, 50, 32, 46, 0 },
    { 321, 32, 32, 64, 0 },
    { 360, 16, 44, 80, 6 },
    { 405,  0, 44, 96, 6 },
    { 450,  1, 44, 95, 6 }
};

typedef struct {
    int quadro;
    float duracao;
} PassoObst;

#define NUM_PASSOS_OBST 13
static const PassoObst passosObst[NUM_PASSOS_OBST] = {
    {1, 0.10f}, {2, 0.10f}, {3, 0.10f},
    {4, 0.06f}, {5, 0.06f}, {6, 0.06f},
    {7, 0.50f},
    {6, 0.07f}, {5, 0.07f}, {4, 0.07f},
    {3, 0.07f}, {2, 0.07f}, {1, 0.07f}
};

int quadroObstaculo(const Plataforma *p) {
    if (p->obstEstado == 1) return passosObst[p->obstPasso].quadro;
    return 0;
}

void atualizarObstaculo(Plataforma *p, Rectangle recJogador, float dt) {
    if (p->obstEstado == 0) {
        float centroX = p->pos.x + p->largura / 2.0f;
        float centroY = p->pos.y - 16.0f;
        float dx = (recJogador.x + recJogador.width / 2.0f) - centroX;
        float dy = (recJogador.y + recJogador.height / 2.0f) - centroY;

        if (fabsf(dx) < OBST_ALCANCE_X && fabsf(dy) < OBST_ALCANCE_Y) {
            p->obstEstado = 1;
            p->obstPasso = 0;
            p->obstTempo = 0.0f;
        }
    }
    else if (p->obstEstado == 1) {
        p->obstTempo += dt;
        while (p->obstEstado == 1 && p->obstTempo >= passosObst[p->obstPasso].duracao) {
            p->obstTempo -= passosObst[p->obstPasso].duracao;
            p->obstPasso++;
            if (p->obstPasso >= NUM_PASSOS_OBST) {
                p->obstEstado = 2;
                p->obstTempo = 0.0f;
            }
        }
    }
    else {
        p->obstTempo += dt;
        if (p->obstTempo >= OBST_RECARGA) {
            p->obstEstado = 0;
            p->obstTempo = 0.0f;
        }
    }
}

int obstaculoColide(const Plataforma *p, Rectangle recJogador) {
    float pesJogador = recJogador.y + recJogador.height;
    if (pesJogador > p->pos.y + OBST_MARGEM_PES) return 0;

    float centroX = p->pos.x + p->largura / 2.0f;

    Rectangle caixa = { centroX - LARGURA_OBSTACULO / 2.0f, p->pos.y - ALTURA_OBSTACULO,
                        LARGURA_OBSTACULO, ALTURA_OBSTACULO };
    if (CheckCollisionRecs(recJogador, caixa)) return 1;

    int quadro = quadroObstaculo(p);
    if (quadro >= QUADRO_LUVA_MIN) {
        QuadroObst q = quadrosObst[quadro];
        Rectangle luva = { centroX - LUVA_LARGURA / 2.0f, p->pos.y - q.h + 4.0f,
                           (float)LUVA_LARGURA, q.h - 4.0f };
        if (CheckCollisionRecs(recJogador, luva)) return 1;
    }

    return 0;
}
