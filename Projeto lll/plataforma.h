#ifndef PLATAFORMA_H
#define PLATAFORMA_H

/*
 * plataforma.h - geracao, rolagem e reciclagem das plataformas (usa a lista encadeada).
 */

#include "tipos.h"
#include "lista.h"

/* Limpa a lista e gera 'numPlats' plataformas, da mais baixa (inicio) para a mais alta (fim). */
void gerarPlataformas(ListaPlataformas *lista, int numPlats, ConfigDificuldade cfg);

/* Desce todas as plataformas; as que saem da tela viram nos removidos e novos nos entram no topo. */
void rolarPlataformas(ListaPlataformas *lista, ConfigDificuldade cfg, float dt);

#endif
