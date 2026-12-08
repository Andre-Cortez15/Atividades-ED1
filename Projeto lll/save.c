#include <stdio.h>
#include "save.h"

static void resetarDados(DadosSave *dados) {
    dados->moedasTotais = 0;
    dados->skinSelecionada = 0;
    dados->skinsDesbloqueadas[0] = 1;
    for (int i = 1; i < NUM_SKINS_LOJA; i++) {
        dados->skinsDesbloqueadas[i] = 0;
    }
    for (int i = 0; i < MAX_RECORDES; i++) {
        dados->recordes[i].moedas = 0;
        dados->recordes[i].tempoVivo = 0.0f;
    }
}

void carregarDados(DadosSave *dados) {
    FILE *f = fopen(ARQUIVO_SAVE, "rb");
    int resetarSave = 0;

    if (f != NULL) {
        if (fread(dados, sizeof(DadosSave), 1, f) != 1) {
            resetarSave = 1;   /* arquivo incompleto/corrompido */
        }
        fclose(f);

        /* Validacao contra dados corrompidos de versoes anteriores */
        if (!resetarSave) {
            for (int i = 0; i < MAX_RECORDES; i++) {
                if (dados->recordes[i].moedas < 0 || dados->recordes[i].moedas > 10000 || dados->recordes[i].tempoVivo < 0) {
                    resetarSave = 1;
                    break;
                }
            }
        }
        if (!resetarSave) {
            if (dados->skinSelecionada < 0 || dados->skinSelecionada >= NUM_SKINS_LOJA || dados->moedasTotais < 0) {
                resetarSave = 1;
            }
        }
    } else {
        resetarSave = 1;
    }

    if (resetarSave) {
        resetarDados(dados);
        salvarDados(dados);
    }
}

void salvarDados(const DadosSave *dados) {
    FILE *f = fopen(ARQUIVO_SAVE, "wb");
    if (f != NULL) {
        fwrite(dados, sizeof(DadosSave), 1, f);
        fclose(f);
    }
}

void ordenarRanking(Recorde *recordes, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int trocar = 0;
            if (recordes[j].moedas < recordes[j + 1].moedas) {
                trocar = 1;
            } else if (recordes[j].moedas == recordes[j + 1].moedas && recordes[j].tempoVivo < recordes[j + 1].tempoVivo) {
                trocar = 1;
            }

            if (trocar) {
                Recorde temp = recordes[j];
                recordes[j] = recordes[j + 1];
                recordes[j + 1] = temp;
            }
        }
    }
}

int buscarPosicaoRanking(const Recorde *recordes, int n, int moedas, float tempo) {
    for (int i = 0; i < n; i++) {
        if (moedas > recordes[i].moedas || (moedas == recordes[i].moedas && tempo > recordes[i].tempoVivo)) {
            return i;
        }
    }
    return n;
}

void registrarRecorde(DadosSave *dados, int moedas, float tempoVivo) {
    int pos = buscarPosicaoRanking(dados->recordes, MAX_RECORDES, moedas, tempoVivo);
    if (pos < MAX_RECORDES) {
        for (int i = MAX_RECORDES - 1; i > pos; i--) {
            dados->recordes[i] = dados->recordes[i - 1];
        }
        dados->recordes[pos].moedas = moedas;
        dados->recordes[pos].tempoVivo = tempoVivo;
    }
    ordenarRanking(dados->recordes, MAX_RECORDES);
}

void formatarTempo(float totalSegundos, char *buffer, size_t tamanhoBuffer) {
    int minutos = (int)totalSegundos / 60;
    int segundos = (int)totalSegundos % 60;
    if (minutos > 0) {
        snprintf(buffer, tamanhoBuffer, "%dm %02ds", minutos, segundos);
    } else {
        snprintf(buffer, tamanhoBuffer, "%ds", segundos);
    }
}
