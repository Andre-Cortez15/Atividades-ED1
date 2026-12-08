#include <stdlib.h>
#include "lista.h"

void lista_iniciar(ListaPlataformas *lista) {
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

Plataforma *lista_inserir_fim(ListaPlataformas *lista, Plataforma p) {
    NoPlataforma *no = (NoPlataforma *)malloc(sizeof(NoPlataforma));
    if (no == NULL) return NULL;

    no->dados = p;
    no->prox = NULL;

    if (lista->fim == NULL) {
        lista->inicio = no;
    } else {
        lista->fim->prox = no;
    }
    lista->fim = no;
    lista->tamanho++;

    return &no->dados;
}

int lista_remover_se(ListaPlataformas *lista, int (*condicao)(const Plataforma *)) {
    int removidos = 0;
    NoPlataforma *anterior = NULL;
    NoPlataforma *atual = lista->inicio;

    while (atual != NULL) {
        NoPlataforma *proximo = atual->prox;

        if (condicao(&atual->dados)) {
            if (anterior != NULL) anterior->prox = proximo;
            else lista->inicio = proximo;

            if (atual == lista->fim) lista->fim = anterior;

            free(atual);
            lista->tamanho--;
            removidos++;
        } else {
            anterior = atual;
        }
        atual = proximo;
    }

    return removidos;
}

void lista_limpar(ListaPlataformas *lista) {
    NoPlataforma *atual = lista->inicio;
    while (atual != NULL) {
        NoPlataforma *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    lista_iniciar(lista);
}
