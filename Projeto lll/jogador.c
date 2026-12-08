#include "jogador.h"
#include "audio.h"
#include "obstaculo.h"
#include "plataforma.h"

void inicializarPersonagem(Personagem *p, int skinID) {
    p->pos.x = LARGURA_TELA / 2.0f - LARGURA_JOGADOR / 2.0f;
    p->pos.y = (ALTURA_TELA - 100.0f) - ALTURA_JOGADOR;
    p->velocidade_y = 0.0f;
    p->moedas = 0;
    p->pontuacao = 0;
    p->vidas = MAX_CORACOES;
    p->temPuloDuplo = 0;
    p->pulosRestantes = 0;
    p->skinAtual = skinID;
    p->tempoVivo = 0.0f;
}

int atualizarFisica(Personagem *p, ListaPlataformas *plataformas, float dt, ConfigDificuldade cfg) {
    float velHorizontal = 380.0f;

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  p->pos.x -= velHorizontal * dt;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) p->pos.x += velHorizontal * dt;

    if (p->pos.x < 0) p->pos.x = 0;
    if (p->pos.x > LARGURA_TELA - LARGURA_JOGADOR) p->pos.x = LARGURA_TELA - LARGURA_JOGADOR;

    p->velocidade_y += GRAVIDADE * dt;
    p->pos.y += p->velocidade_y * dt;

    Rectangle recJogador = { p->pos.x, p->pos.y, LARGURA_JOGADOR, ALTURA_JOGADOR };

    /* Obstaculos: anima e testa colisao percorrendo a lista. */
    for (NoPlataforma *no = plataformas->inicio; no != NULL; no = no->prox) {
        Plataforma *pl = &no->dados;
        if (pl->temObstaculo) {
            atualizarObstaculo(pl, recJogador, dt);

            if (obstaculoColide(pl, recJogador)) {
                return 1;
            }
        }
    }

    int noChao = 0;

    /* Pouso nas plataformas (so quando esta caindo). */
    if (p->velocidade_y >= 0) {
        for (NoPlataforma *no = plataformas->inicio; no != NULL; no = no->prox) {
            Plataforma *pl = &no->dados;
            if (p->pos.x < pl->pos.x + pl->largura &&
                p->pos.x + LARGURA_JOGADOR > pl->pos.x &&
                p->pos.y + ALTURA_JOGADOR >= pl->pos.y &&
                p->pos.y + ALTURA_JOGADOR <= pl->pos.y + pl->altura + 12) {

                p->pos.y = pl->pos.y - ALTURA_JOGADOR;
                p->velocidade_y = 0;
                noChao = 1;

                if (pl->temMoeda) {
                    p->moedas += VALOR_MOEDA;
                    pl->temMoeda = 0;
                }

                if (pl->poder != PODER_NENHUM) {
                    if (pl->poder == PODER_VIDA_EXTRA) {
                        if (p->vidas < MAX_CORACOES) p->vidas++;
                    }
                    else if (pl->poder == PODER_PULO_DUPLO) p->temPuloDuplo = 1;
                    pl->poder = PODER_NENHUM;
                }
            }
        }
    }

    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_W)) {
        if (noChao) {
            p->velocidade_y = -cfg.forcaPulo;
            if (p->temPuloDuplo) p->pulosRestantes = 1;
            tocarSom(SOM_PULO);
        } else if (p->temPuloDuplo && p->pulosRestantes > 0) {
            p->velocidade_y = -cfg.forcaPulo * 1.25f;
            p->pulosRestantes--;
            p->temPuloDuplo = 0;
            tocarSom(SOM_PULO);
        }
    }

    /* Rolagem da tela: remove plataformas que sairam e insere novas no topo da lista. */
    rolarPlataformas(plataformas, cfg, dt);

    if (noChao && p->velocidade_y >= 0) {
        p->pos.y += cfg.velocidadeScroll * dt;
    }

    return 0;
}

int perderVida(Personagem *p, ConfigDificuldade cfg) {
    p->vidas--;

    if (p->vidas > 0) {
        tocarSom(SOM_MORTE);
        p->pos.y = ALTURA_TELA / 2.0f;
        p->pos.x = LARGURA_TELA / 2.0f - LARGURA_JOGADOR / 2.0f;
        p->velocidade_y = -cfg.forcaPulo;
        return 1;
    }

    tocarSom(SOM_MORTE_FINAL);
    return 0;
}
