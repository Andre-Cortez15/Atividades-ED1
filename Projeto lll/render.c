#include <stdio.h>
#include "render.h"
#include "recursos.h"
#include "obstaculo.h"
#include "save.h"

void desenharFundo(void) {
    if (texFundo.id == 0) {
        ClearBackground((Color){ 135, 206, 235, 255 });
        return;
    }
    DrawTexturePro(
        texFundo,
        (Rectangle){ 0, 0, (float)texFundo.width, (float)texFundo.height },
        (Rectangle){ 0, 0, LARGURA_TELA, ALTURA_TELA },
        (Vector2){ 0, 0 },
        0.0f,
        WHITE
    );
}

void desenharSkin(int skinID, Rectangle destino, Color tinta) {
    Texture2D tex = texSkins[skinID];

    if (tex.id == 0) {
        DrawRectangleRec(destino, (tinta.r == WHITE.r && tinta.g == WHITE.g && tinta.b == WHITE.b)
                                    ? catalogoSkins[skinID].cor : DARKGRAY);
        return;
    }

    DrawTexturePro(
        tex,
        (Rectangle){ 0, 0, (float)tex.width, (float)tex.height },
        destino,
        (Vector2){ 0, 0 },
        0.0f,
        tinta
    );
}

void desenharCoracao(int x, int y, int escala, int cheio) {
    static const char *forma[8] = {
        ".OOO.OOO.",
        "OHHRORRRO",
        "OHRRRRRRO",
        "ORRRRRRRO",
        ".ORRRRRO.",
        "..ORRRO..",
        "...ORO...",
        "....O...."
    };

    Color corContorno = cheio ? (Color){ 90, 10, 25, 255 }    : (Color){ 25, 25, 35, 255 };
    Color corPreench  = cheio ? (Color){ 230, 41, 55, 255 }   : (Color){ 60, 60, 72, 255 };
    Color corBrilho   = cheio ? (Color){ 255, 150, 160, 255 } : (Color){ 95, 95, 108, 255 };

    for (int linha = 0; linha < 8; linha++) {
        for (int coluna = 0; coluna < 9; coluna++) {
            char c = forma[linha][coluna];
            if (c == '.') continue;

            Color cor = corPreench;
            if (c == 'O') cor = corContorno;
            else if (c == 'H') cor = corBrilho;

            DrawRectangle(x + coluna * escala, y + linha * escala, escala, escala, cor);
        }
    }
}

void desenharObstaculo(float centroX, float baseY, int quadro) {
    if (texObstaculo.id == 0) {
        DrawRectangle((int)(centroX - LARGURA_OBSTACULO / 2.0f), (int)(baseY - ALTURA_OBSTACULO),
                      LARGURA_OBSTACULO, ALTURA_OBSTACULO, RED);
        return;
    }

    QuadroObst q = quadrosObst[quadro];
    DrawTexturePro(
        texObstaculo,
        (Rectangle){ (float)q.x, (float)q.y, (float)q.w, (float)q.h },
        (Rectangle){ centroX - (q.caixaX + 16.0f), baseY - q.h, (float)q.w, (float)q.h },
        (Vector2){ 0, 0 },
        0.0f,
        WHITE
    );
}

void desenharCenaJogo(const Personagem *jogador, const ListaPlataformas *plataformas, int partidaIniciada) {
    /* Percorre a lista encadeada desenhando cada plataforma e o que tem em cima dela. */
    for (const NoPlataforma *no = plataformas->inicio; no != NULL; no = no->prox) {
        const Plataforma *pl = &no->dados;

        float alturaNuvem = pl->largura * ((float)NUVEM_ALT / NUVEM_LARG);
        if (texPlataforma.id == 0) {
            DrawRectangle((int)pl->pos.x, (int)pl->pos.y, (int)pl->largura, 12, WHITE);
        } else {
            DrawTexturePro(
                texPlataforma,
                (Rectangle){ NUVEM_X, NUVEM_Y, NUVEM_LARG, NUVEM_ALT },
                (Rectangle){ pl->pos.x, pl->pos.y - NUVEM_OFFSET_Y, (float)pl->largura, alturaNuvem },
                (Vector2){ 0, 0 },
                0.0f,
                WHITE
            );
        }

        if (pl->temMoeda) {
            DrawCircle((int)(pl->pos.x + pl->largura / 2), (int)(pl->pos.y - 12), 8, YELLOW);
        }

        if (pl->temObstaculo) {
            float centroX = pl->pos.x + pl->largura / 2.0f;
            desenharObstaculo(centroX, pl->pos.y, quadroObstaculo(pl));
        }

        if (pl->poder == PODER_VIDA_EXTRA) {
            float posX = pl->pos.x + pl->largura / 2.0f;
            DrawCircle((int)posX, (int)(pl->pos.y - 12), 10, PINK);
            DrawText("+1V", (int)(posX - 10), (int)(pl->pos.y - 18), 12, WHITE);
        }
        else if (pl->poder == PODER_PULO_DUPLO) {
            float posX = pl->pos.x + pl->largura / 2.0f;
            DrawCircle((int)posX, (int)(pl->pos.y - 12), 10, SKYBLUE);
            DrawText("2X", (int)(posX - 8), (int)(pl->pos.y - 18), 12, DARKBLUE);
        }
    }

    desenharSkin(jogador->skinAtual,
                 (Rectangle){ jogador->pos.x, jogador->pos.y, LARGURA_JOGADOR, ALTURA_JOGADOR },
                 WHITE);

    char textoPlacar[50];
    snprintf(textoPlacar, sizeof(textoPlacar), "Moedas: %d", jogador->moedas);
    DrawText(textoPlacar, 20, 20, 22, RAYWHITE);

    for (int i = 0; i < MAX_CORACOES; i++) {
        desenharCoracao(20 + i * (9 * 3 + 6), 52, 3, i < jogador->vidas);
    }

    if (jogador->temPuloDuplo) {
        DrawText("Pulo Duplo: PRONTO!", 20, 90, 18, SKYBLUE);
    }

    if (!partidaIniciada) {
        DrawText("Pressione ESPACO ou W para pular e iniciar!", LARGURA_TELA / 2 - 250, ALTURA_TELA / 2, 22, YELLOW);
    }
}

void desenharTelaJogando(const Personagem *jogador, const ListaPlataformas *plataformas, int partidaIniciada) {
    desenharCenaJogo(jogador, plataformas, partidaIniciada);
    DrawText("ESC: Pausar", LARGURA_TELA - 140, 20, 18, LIGHTGRAY);

    char strTempoHUD[20];
    formatarTempo(jogador->tempoVivo, strTempoHUD, sizeof(strTempoHUD));
    char textoTempo[50];
    snprintf(textoTempo, sizeof(textoTempo), "Tempo: %s", strTempoHUD);
    DrawText(textoTempo, LARGURA_TELA - 180, 50, 22, GOLD);
}

void desenharMenuPrincipal(int opcao, int moedasTotais) {
    DrawText("JUMP HOP", LARGURA_TELA / 2 - 120, ALTURA_TELA / 4, 50, WHITE);

    char strMoedas[50];
    snprintf(strMoedas, sizeof(strMoedas), "Banco: %d Moedas", moedasTotais);
    DrawText(strMoedas, 20, 20, 24, GOLD);

    DrawText((opcao == 0) ? "> JOGAR <" : "  JOGAR  ", LARGURA_TELA / 2 - 85, ALTURA_TELA / 2 - 40, 40, (opcao == 0) ? YELLOW : DARKGRAY);
    DrawText((opcao == 1) ? "> LOJA DE SKINS <" : "  LOJA DE SKINS  ", LARGURA_TELA / 2 - 150, ALTURA_TELA / 2 + 30, 40, (opcao == 1) ? YELLOW : DARKGRAY);
    DrawText((opcao == 2) ? "> RANKING <" : "  RANKING  ", LARGURA_TELA / 2 - 100, ALTURA_TELA / 2 + 100, 40, (opcao == 2) ? YELLOW : DARKGRAY);
    DrawText((opcao == 3) ? "> SAIR <" : "  SAIR  ", LARGURA_TELA / 2 - 75, ALTURA_TELA / 2 + 170, 40, (opcao == 3) ? YELLOW : DARKGRAY);

    DrawText("Setas para escolher e ENTER para confirmar", LARGURA_TELA / 2 - 220, ALTURA_TELA - 80, 20, LIGHTGRAY);
}

void desenharMenuDificuldade(int opcao) {
    DrawText("DIFICULDADE", LARGURA_TELA / 2 - 140, ALTURA_TELA / 4, 40, WHITE);

    Color corFacil = (opcao == 0) ? YELLOW : DARKGRAY;
    Color corMedio = (opcao == 1) ? YELLOW : DARKGRAY;
    Color corDificil = (opcao == 2) ? YELLOW : DARKGRAY;

    DrawText((opcao == 0) ? "> FACIL <" : "  FACIL  ", LARGURA_TELA / 2 - 70, ALTURA_TELA / 2 - 20, 30, corFacil);
    DrawText((opcao == 1) ? "> MEDIO <" : "  MEDIO  ", LARGURA_TELA / 2 - 70, ALTURA_TELA / 2 + 30, 30, corMedio);
    DrawText((opcao == 2) ? "> DIFICIL <" : "  DIFICIL  ", LARGURA_TELA / 2 - 80, ALTURA_TELA / 2 + 80, 30, corDificil);

    DrawText("ESC para voltar ao Menu Principal", LARGURA_TELA / 2 - 170, ALTURA_TELA - 80, 20, LIGHTGRAY);
}

void desenharManual(void) {
    DrawText("COMO JOGAR", LARGURA_TELA / 2 - MeasureText("COMO JOGAR", 40) / 2, 80, 40, YELLOW);

    int startY = 180;
    int espacamento = 45;

    DrawText("CONTROLES:", 50, startY, 24, WHITE);
    DrawText("- Mover: Setas Esquerda/Direita ou A/D", 80, startY + espacamento, 20, LIGHTGRAY);
    DrawText("- Pular: Espaco ou W", 80, startY + espacamento * 2, 20, LIGHTGRAY);
    DrawText("- Pausar: Tecla P ou ESC", 80, startY + espacamento * 3, 20, LIGHTGRAY);

    startY += espacamento * 5;

    DrawText("O QUE ENCONTRAR NO CAMINHO:", 50, startY, 24, WHITE);

    DrawCircle(80, startY + espacamento + 10, 8, YELLOW);
    DrawText("- Moeda (Pegue para comprar SKINS na loja!)", 110, startY + espacamento, 20, LIGHTGRAY);

    desenharObstaculo(86, (float)(startY + espacamento * 2 + 30), 0);
    DrawText("- Obstaculo (Cuidado! Encostar = Perca 1 Coracao)", 110, startY + espacamento * 2 + 2, 20, LIGHTGRAY);

    DrawCircle(80, startY + espacamento * 3 + 10, 10, PINK);
    DrawText("+1V - Vida Extra (Recupera 1 coracao perdido)", 110, startY + espacamento * 3, 20, LIGHTGRAY);

    DrawCircle(80, startY + espacamento * 4 + 10, 10, SKYBLUE);
    DrawText("2X  - Pulo Duplo (Pule novamente enquanto esta no ar!)", 110, startY + espacamento * 4, 20, LIGHTGRAY);

    if ((int)(GetTime() * 2) % 2 == 0) {
        DrawText("Pressione ENTER para Comecar!", LARGURA_TELA / 2 - MeasureText("Pressione ENTER para Comecar!", 24) / 2, ALTURA_TELA - 100, 24, YELLOW);
    }
}

void desenharLoja(const DadosSave *dados, int opcao) {
    DrawText("LOJINHA DE SKINS", LARGURA_TELA / 2 - 160, 50, 40, YELLOW);

    char strMoedas[50];
    snprintf(strMoedas, sizeof(strMoedas), "Saldo: %d Moedas", dados->moedasTotais);
    DrawText(strMoedas, LARGURA_TELA / 2 - MeasureText(strMoedas, 24) / 2, 110, 24, GOLD);

    for (int i = 0; i < NUM_SKINS_LOJA; i++) {
        int caixaX = LARGURA_TELA / 2 - 170;
        int caixaY = 180 + i * 90;

        Color corBorda = (opcao == i) ? YELLOW : DARKGRAY;
        DrawRectangleLines(caixaX, caixaY, 340, 70, corBorda);

        Color tintaSkin = dados->skinsDesbloqueadas[i] ? WHITE : DARKGRAY;
        desenharSkin(i, (Rectangle){ (float)(caixaX + 15), (float)(caixaY + 10), 50, 50 }, tintaSkin);
        DrawText(catalogoSkins[i].nome, caixaX + 80, caixaY + 15, 20, WHITE);

        if (dados->skinsDesbloqueadas[i]) {
            if (dados->skinSelecionada == i) {
                DrawText(">> EQUIPADO <<", caixaX + 80, caixaY + 40, 18, GREEN);
            } else {
                DrawText("Aperte ENTER para Equipar", caixaX + 80, caixaY + 40, 14, LIGHTGRAY);
            }
        } else {
            char strPreco[64];
            snprintf(strPreco, sizeof(strPreco), "Preco: %d (ENTER P/ COMPRAR)", catalogoSkins[i].preco);
            Color corPreco = (dados->moedasTotais >= catalogoSkins[i].preco) ? GREEN : RED;
            DrawText(strPreco, caixaX + 80, caixaY + 40, 16, corPreco);
        }
    }

    DrawText("Setas: Mover | ESC: Voltar ao Menu", LARGURA_TELA / 2 - 200, ALTURA_TELA - 80, 20, LIGHTGRAY);
}

void desenharRanking(const DadosSave *dados) {
    DrawText("TOP 5 TEMPOS", LARGURA_TELA / 2 - 160, 80, 40, YELLOW);

    for (int i = 0; i < MAX_RECORDES; i++) {
        char linha[150];
        char strTempo[20];
        formatarTempo(dados->recordes[i].tempoVivo, strTempo, sizeof(strTempo));

        snprintf(linha, sizeof(linha), "%d. %d Moedas | %s", i + 1, dados->recordes[i].moedas, strTempo);
        DrawText(linha, LARGURA_TELA / 2 - 130, 180 + (i * 60), 24, WHITE);
    }

    DrawText("Pressione ESC para voltar", LARGURA_TELA / 2 - 150, ALTURA_TELA - 80, 24, LIGHTGRAY);
}

void desenharPausa(const Personagem *jogador, const ListaPlataformas *plataformas, int partidaIniciada, int opcao) {
    desenharCenaJogo(jogador, plataformas, partidaIniciada);
    DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, ColorAlpha(BLACK, 0.7f));

    DrawText("JOGO PAUSADO", LARGURA_TELA / 2 - 140, ALTURA_TELA / 3 - 40, 40, WHITE);

    Color corVoltar = (opcao == 0) ? YELLOW : RAYWHITE;
    Color corReiniciar = (opcao == 1) ? YELLOW : RAYWHITE;
    Color corMenu = (opcao == 2) ? YELLOW : RAYWHITE;

    DrawText((opcao == 0) ? "> Continuar <" : "  Continuar  ", LARGURA_TELA / 2 - 100, ALTURA_TELA / 2 - 10, 24, corVoltar);
    DrawText((opcao == 1) ? "> Reiniciar <" : "  Reiniciar  ", LARGURA_TELA / 2 - 100, ALTURA_TELA / 2 + 40, 24, corReiniciar);
    DrawText((opcao == 2) ? "> Voltar ao Menu <" : "  Voltar ao Menu  ", LARGURA_TELA / 2 - 120, ALTURA_TELA / 2 + 90, 24, corMenu);
}

void desenharGameOver(const Personagem *jogador, float temporizador) {
    DrawText("GAME OVER", LARGURA_TELA / 2 - 120, ALTURA_TELA / 3, 40, RED);

    char textoRetorno[50];
    snprintf(textoRetorno, sizeof(textoRetorno), "Retornando ao Menu em: %d s", (int)temporizador + 1);
    DrawText(textoRetorno, LARGURA_TELA / 2 - MeasureText(textoRetorno, 22) / 2, ALTURA_TELA / 2, 22, LIGHTGRAY);

    char strTempoGO[20];
    formatarTempo(jogador->tempoVivo, strTempoGO, sizeof(strTempoGO));
    char moedas[100];
    snprintf(moedas, sizeof(moedas), "Voce coletou %d moedas em %s!", jogador->moedas, strTempoGO);
    DrawText(moedas, LARGURA_TELA / 2 - MeasureText(moedas, 20) / 2, ALTURA_TELA / 2 + 40, 20, GOLD);
}
