#include "plataforma.h"

static void sortearConteudoPlataforma(Plataforma *p, ConfigDificuldade cfg, int permitirObstaculo) {
    p->obstEstado = 0;
    p->obstPasso = 0;
    p->obstTempo = 0.0f;
    int chanceRealObstaculo = permitirObstaculo ? cfg.chanceObstaculo : 0;

    if (GetRandomValue(1, 100) <= chanceRealObstaculo) {
        p->temObstaculo = 1;
        p->temMoeda = 0;
        p->poder = PODER_NENHUM;
    } else {
        p->temObstaculo = 0;
        int sorteio = GetRandomValue(1, 100);
        if (sorteio <= 35) {
            p->temMoeda = 1;
            p->poder = PODER_NENHUM;
        } else if (sorteio <= 55) {
            p->temMoeda = 0;
            p->poder = (GetRandomValue(0, 1) == 0) ? PODER_VIDA_EXTRA : PODER_PULO_DUPLO;
        } else {
            p->temMoeda = 0;
            p->poder = PODER_NENHUM;
        }
    }
}

/* Y da plataforma mais alta da lista (menor valor de y). */
static float topoDaLista(const ListaPlataformas *lista) {
    float minY = ALTURA_TELA;
    for (const NoPlataforma *no = lista->inicio; no != NULL; no = no->prox) {
        if (no->dados.pos.y < minY) minY = no->dados.pos.y;
    }
    return minY;
}

static int saiuDaTela(const Plataforma *p) {
    return p->pos.y > ALTURA_TELA;
}

/* Cria uma plataforma nova acima de 'y' e a insere no fim da lista. */
static void inserirPlataformaNova(ListaPlataformas *lista, ConfigDificuldade cfg, float y, int permitirObstaculo) {
    Plataforma p;
    p.largura = cfg.larguraPlataforma;
    p.altura = ALTURA_PLATAFORMA;
    p.pos.x = (float)GetRandomValue(20, LARGURA_TELA - p.largura - 20);
    p.pos.y = y;
    sortearConteudoPlataforma(&p, cfg, permitirObstaculo);
    lista_inserir_fim(lista, p);
}

void gerarPlataformas(ListaPlataformas *lista, int numPlats, ConfigDificuldade cfg) {
    lista_limpar(lista);

    /* Plataforma inicial (chao do jogador): sem moeda, obstaculo ou poder. */
    Plataforma inicial;
    inicial.largura = cfg.larguraPlataforma;
    inicial.altura = ALTURA_PLATAFORMA;
    inicial.pos.x = LARGURA_TELA / 2.0f - inicial.largura / 2.0f;
    inicial.pos.y = ALTURA_TELA - 100.0f;
    inicial.temMoeda = 0;
    inicial.temObstaculo = 0;
    inicial.obstEstado = 0;
    inicial.obstPasso = 0;
    inicial.obstTempo = 0.0f;
    inicial.poder = PODER_NENHUM;
    lista_inserir_fim(lista, inicial);

    float yBase = inicial.pos.y - GetRandomValue(DISTANCIA_MIN_PLATAFORMA, DISTANCIA_MAX_PLATAFORMA);

    for (int i = 1; i < numPlats; i++) {
        inserirPlataformaNova(lista, cfg, yBase, i >= 10);
        yBase -= GetRandomValue(DISTANCIA_MIN_PLATAFORMA, DISTANCIA_MAX_PLATAFORMA);
    }
}

void rolarPlataformas(ListaPlataformas *lista, ConfigDificuldade cfg, float dt) {
    for (NoPlataforma *no = lista->inicio; no != NULL; no = no->prox) {
        no->dados.pos.y += cfg.velocidadeScroll * dt;
    }

    /* Remove os nos que passaram da borda de baixo... */
    int removidas = lista_remover_se(lista, saiuDaTela);

    /* ...e repoe a mesma quantidade no topo, mantendo a lista com o mesmo tamanho. */
    for (int i = 0; i < removidas; i++) {
        float y = topoDaLista(lista) - GetRandomValue(DISTANCIA_MIN_PLATAFORMA, DISTANCIA_MAX_PLATAFORMA);
        inserirPlataformaNova(lista, cfg, y, 1);
    }
}
