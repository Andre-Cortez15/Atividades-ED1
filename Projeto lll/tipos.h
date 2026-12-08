#ifndef TIPOS_H
#define TIPOS_H

/*
 * tipos.h - constantes, enums e structs compartilhados por todos os modulos.
 */

#include "raylib.h"

#define LARGURA_TELA 800
#define ALTURA_TELA 900
#define FPS 60
#define GRAVIDADE 900.0f

#define MIN_FORCA_PULO 380.0f

#define LARGURA_JOGADOR 70
#define ALTURA_JOGADOR 70

#define MAX_PLATAFORMAS 30

#define DISTANCIA_MIN_PLATAFORMA 120
#define DISTANCIA_MAX_PLATAFORMA 180
#define ALTURA_PLATAFORMA 20

#define NUVEM_X 0
#define NUVEM_Y 28
#define NUVEM_LARG 56
#define NUVEM_ALT 27
#define NUVEM_OFFSET_Y 6

#define OBST_ALCANCE_X 110.0f
#define OBST_ALCANCE_Y 170.0f
#define OBST_RECARGA 1.2f
#define QUADRO_LUVA_MIN 4
#define LUVA_LARGURA 15
#define OBST_MARGEM_PES 8.0f

#define LARGURA_OBSTACULO 20
#define ALTURA_OBSTACULO 17

#define VALOR_MOEDA 1
#define MAX_CORACOES 3
#define TAM_NOME_SKIN 50
#define TEMPO_CONTAGEM_RETORNO 8

#define ARQUIVO_SAVE "save.dat"
#define NUM_SKINS_LOJA 4
#define TAXA_ACELERACAO 1.0f
#define TAXA_REDUCAO_PULO 1.5f

#define MAX_RECORDES 5

typedef enum { MENU_PRINCIPAL, MENU_DIFICULDADE, MANUAL, LOJA, RANKING, JOGANDO, PAUSA, GAMEOVER } EstadoJogo;
typedef enum { FACIL, MEDIO, DIFICIL } Dificuldade;
typedef enum { PODER_NENHUM, PODER_VIDA_EXTRA, PODER_PULO_DUPLO } TipoPoder;

typedef struct {
    float velocidadeScroll;
    int larguraPlataforma;
    int chanceObstaculo;
    float forcaPulo;
} ConfigDificuldade;

typedef struct {
    float x;
    float y;
} Posicao;

typedef struct {
    Posicao pos;
    int largura;
    int altura;
    int temMoeda;
    int temObstaculo;
    TipoPoder poder;
    int obstEstado;
    int obstPasso;
    float obstTempo;
} Plataforma;

typedef struct {
    Posicao pos;
    float velocidade_y;
    int moedas;
    int pontuacao;
    int vidas;
    int temPuloDuplo;
    int pulosRestantes;
    int skinAtual;
    float tempoVivo;
} Personagem;

typedef struct {
    char nome[TAM_NOME_SKIN];
    Color cor;
    int preco;
} InfoSkin;

typedef struct {
    int moedas;
    float tempoVivo;
} Recorde;

typedef struct {
    int moedasTotais;
    int skinSelecionada;
    int skinsDesbloqueadas[NUM_SKINS_LOJA];
    Recorde recordes[MAX_RECORDES];
} DadosSave;

#endif
