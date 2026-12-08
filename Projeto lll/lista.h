#ifndef LISTA_H
#define LISTA_H

/*
 * lista.h - Lista simplesmente encadeada de plataformas.
 *
 * O jogo guarda as plataformas nessa lista (em vez de um vetor fixo):
 *   - inicio = plataforma mais BAIXA da tela (a mais antiga);
 *   - fim    = plataforma mais ALTA da tela (a mais nova).
 * Quando uma plataforma sai pela parte de baixo, o no e removido (free) e
 * um novo no e inserido no fim (malloc), la no topo.
 */

#include <stddef.h>
#include "tipos.h"

typedef struct NoPlataforma {
    Plataforma dados;
    struct NoPlataforma *prox;
} NoPlataforma;

typedef struct {
    NoPlataforma *inicio;
    NoPlataforma *fim;
    int tamanho;
} ListaPlataformas;

/* Deixa a lista vazia e pronta para uso. */
void lista_iniciar(ListaPlataformas *lista);

/* Insere uma copia de 'p' no fim. Retorna ponteiro para o dado guardado, ou NULL se faltar memoria. */
Plataforma *lista_inserir_fim(ListaPlataformas *lista, Plataforma p);

/* Remove todos os nos para os quais condicao(dado) != 0. Retorna quantos foram removidos. */
int lista_remover_se(ListaPlataformas *lista, int (*condicao)(const Plataforma *));

/* Libera todos os nos e deixa a lista vazia. */
void lista_limpar(ListaPlataformas *lista);

#endif
