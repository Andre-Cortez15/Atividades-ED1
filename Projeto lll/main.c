#include <stdlib.h>
#include "raylib.h"
#include "tipos.h"
#include "lista.h"
#include "plataforma.h"
#include "jogador.h"
#include "save.h"
#include "recursos.h"
#include "audio.h"
#include "render.h"

int main(void) {
    SetTraceLogLevel(LOG_WARNING);

    InitWindow(LARGURA_TELA, ALTURA_TELA, "Jump Hop - Game");
    SetTargetFPS(FPS);
    SetExitKey(KEY_NULL);

    ChangeDirectory(GetApplicationDirectory());

    carregarRecursos();
    carregarAudio();

    EstadoJogo estadoAtual = MENU_PRINCIPAL;
    int opcaoMenuPrincipal = 0;
    int opcaoDificuldade = 1;

    float temporizador = 0.0f;
    int partidaIniciada = 0;
    int opcaoPausa = 0;
    int opcaoLoja = 0;
    int deveSairDoJogo = 0;

    DadosSave dadosSave;
    carregarDados(&dadosSave);

    ConfigDificuldade niveisDificuldade[3] = {
        { 50.0f,  180, 15, 550.0f },
        { 90.0f,  140, 35, 550.0f },
        { 130.0f, 110, 55, 550.0f }
    };

    ConfigDificuldade cfgAtual = niveisDificuldade[MEDIO];

    ListaPlataformas plataformas;
    lista_iniciar(&plataformas);

    Personagem jogador = {0};
    inicializarPersonagem(&jogador, dadosSave.skinSelecionada);

    while (!WindowShouldClose() && !deveSairDoJogo) {
        float dt = GetFrameTime();

        if (estadoAtual == MENU_PRINCIPAL) {
            if (IsKeyPressed(KEY_UP)) {
                opcaoMenuPrincipal--;
                if (opcaoMenuPrincipal < 0) opcaoMenuPrincipal = 3;
            }
            if (IsKeyPressed(KEY_DOWN)) {
                opcaoMenuPrincipal++;
                if (opcaoMenuPrincipal > 3) opcaoMenuPrincipal = 0;
            }

            if (IsKeyPressed(KEY_ENTER)) {
                if (opcaoMenuPrincipal == 0) estadoAtual = MENU_DIFICULDADE;
                else if (opcaoMenuPrincipal == 1) { estadoAtual = LOJA; opcaoLoja = dadosSave.skinSelecionada; }
                else if (opcaoMenuPrincipal == 2) estadoAtual = RANKING;
                else if (opcaoMenuPrincipal == 3) deveSairDoJogo = 1;
            }
        }
        else if (estadoAtual == RANKING) {
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
                estadoAtual = MENU_PRINCIPAL;
            }
        }
        else if (estadoAtual == MENU_DIFICULDADE) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                estadoAtual = MENU_PRINCIPAL;
            }
            if (IsKeyPressed(KEY_UP)) {
                opcaoDificuldade--;
                if (opcaoDificuldade < 0) opcaoDificuldade = 2;
            }
            if (IsKeyPressed(KEY_DOWN)) {
                opcaoDificuldade++;
                if (opcaoDificuldade > 2) opcaoDificuldade = 0;
            }

            if (IsKeyPressed(KEY_ENTER)) {
                cfgAtual = niveisDificuldade[opcaoDificuldade];

                pararSom(SOM_MORTE_FINAL);   /* o som de game over (8s) pode ainda estar tocando */
                inicializarPersonagem(&jogador, dadosSave.skinSelecionada);
                gerarPlataformas(&plataformas, MAX_PLATAFORMAS, cfgAtual);
                estadoAtual = MANUAL;
                partidaIniciada = 0;
            }
        }
        else if (estadoAtual == MANUAL) {
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                estadoAtual = JOGANDO;
            }
        }
        else if (estadoAtual == LOJA) {
            if (IsKeyPressed(KEY_ESCAPE) || (IsKeyPressed(KEY_ENTER) && dadosSave.skinsDesbloqueadas[opcaoLoja] && dadosSave.skinSelecionada == opcaoLoja)) {
                estadoAtual = MENU_PRINCIPAL;
            }

            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_RIGHT)) {
                opcaoLoja = (opcaoLoja + 1) % NUM_SKINS_LOJA;
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_LEFT)) {
                opcaoLoja = (opcaoLoja - 1 + NUM_SKINS_LOJA) % NUM_SKINS_LOJA;
            }

            if (IsKeyPressed(KEY_ENTER)) {
                if (dadosSave.skinsDesbloqueadas[opcaoLoja]) {
                    dadosSave.skinSelecionada = opcaoLoja;
                    salvarDados(&dadosSave);
                    estadoAtual = MENU_PRINCIPAL;
                } else if (dadosSave.moedasTotais >= catalogoSkins[opcaoLoja].preco) {
                    dadosSave.moedasTotais -= catalogoSkins[opcaoLoja].preco;
                    dadosSave.skinsDesbloqueadas[opcaoLoja] = 1;
                    dadosSave.skinSelecionada = opcaoLoja;
                    salvarDados(&dadosSave);
                    estadoAtual = MENU_PRINCIPAL;
                }
            }
        }
        else if (estadoAtual == JOGANDO) {
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                estadoAtual = PAUSA;
                opcaoPausa = 0;
            }
            else if (!partidaIniciada) {
                if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_W)) {
                    partidaIniciada = 1;
                    jogador.velocidade_y = -cfgAtual.forcaPulo;
                    tocarSom(SOM_PULO);
                }
            }
            else {
                jogador.tempoVivo += dt;

                cfgAtual.velocidadeScroll += TAXA_ACELERACAO * dt;
                cfgAtual.forcaPulo -= TAXA_REDUCAO_PULO * dt;
                if (cfgAtual.forcaPulo < MIN_FORCA_PULO) cfgAtual.forcaPulo = MIN_FORCA_PULO;

                int morreuParaObstaculo = atualizarFisica(&jogador, &plataformas, dt, cfgAtual);

                if (jogador.pos.y > ALTURA_TELA || morreuParaObstaculo) {
                    /* perderVida() toca morte.wav (ou morteFinal.wav no ultimo coracao) */
                    if (!perderVida(&jogador, cfgAtual)) {
                        dadosSave.moedasTotais += jogador.moedas;
                        registrarRecorde(&dadosSave, jogador.moedas, jogador.tempoVivo);
                        salvarDados(&dadosSave);

                        estadoAtual = GAMEOVER;
                        temporizador = TEMPO_CONTAGEM_RETORNO;
                    }
                }
            }
        }
        else if (estadoAtual == PAUSA) {
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                estadoAtual = JOGANDO;
            }

            if (IsKeyPressed(KEY_UP)) {
                opcaoPausa--;
                if (opcaoPausa < 0) opcaoPausa = 2;
            }
            if (IsKeyPressed(KEY_DOWN)) {
                opcaoPausa++;
                if (opcaoPausa > 2) opcaoPausa = 0;
            }

            if (IsKeyPressed(KEY_ENTER)) {
                if (opcaoPausa == 0) {
                    estadoAtual = JOGANDO;
                }
                else if (opcaoPausa == 1) {
                    dadosSave.moedasTotais += jogador.moedas;
                    salvarDados(&dadosSave);

                    cfgAtual = niveisDificuldade[opcaoDificuldade];
                    pararSom(SOM_MORTE_FINAL);
                    inicializarPersonagem(&jogador, dadosSave.skinSelecionada);
                    gerarPlataformas(&plataformas, MAX_PLATAFORMAS, cfgAtual);
                    estadoAtual = JOGANDO;
                    partidaIniciada = 0;
                }
                else if (opcaoPausa == 2) {
                    dadosSave.moedasTotais += jogador.moedas;
                    salvarDados(&dadosSave);
                    estadoAtual = MENU_PRINCIPAL;
                }
            }
        }
        else if (estadoAtual == GAMEOVER) {
            temporizador -= dt;
            if (temporizador <= 0.0f || IsKeyPressed(KEY_ENTER)) {
                estadoAtual = MENU_PRINCIPAL;
            }
        }

        BeginDrawing();
        ClearBackground(DARKBLUE);
        desenharFundo();

        switch (estadoAtual) {
            case MENU_PRINCIPAL:   desenharMenuPrincipal(opcaoMenuPrincipal, dadosSave.moedasTotais); break;
            case RANKING:          desenharRanking(&dadosSave); break;
            case MENU_DIFICULDADE: desenharMenuDificuldade(opcaoDificuldade); break;
            case MANUAL:           desenharManual(); break;
            case LOJA:             desenharLoja(&dadosSave, opcaoLoja); break;
            case JOGANDO:          desenharTelaJogando(&jogador, &plataformas, partidaIniciada); break;
            case PAUSA:            desenharPausa(&jogador, &plataformas, partidaIniciada, opcaoPausa); break;
            case GAMEOVER:         desenharGameOver(&jogador, temporizador); break;
        }

        EndDrawing();
    }

    lista_limpar(&plataformas);
    descarregarAudio();
    descarregarRecursos();
    CloseWindow();
    return 0;
}
