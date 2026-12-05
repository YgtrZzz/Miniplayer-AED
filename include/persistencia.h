#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "lse.h"

/* Salva a biblioteca em arquivo texto (id;titulo;artista;duracao). Retorna 1 ou 0 em erro. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);

/* Carrega biblioteca de arquivo texto e retorna nova LSE dona das musicas, ou NULL em erro. */
t_lse *biblioteca_carregar(const char *caminho);

#endif
