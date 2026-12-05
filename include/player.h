#ifndef PLAYER_H
#define PLAYER_H

#include "musica.h"

/* Tipo opaco: musica atual, pilhas de historico/avanco e fila ficam em player.c. */
typedef struct player t_player;

/* Cria controlador sem musica atual, pilhas vazias e fila vazia. Retorna NULL em erro. */
t_player *player_criar(void);

/* Reproduz m (empilha atual no historico e limpa avanco). Retorna 1 ou 0 em erro. */
int player_reproduzir(t_player *p, t_musica *m);

/* Volta para o topo do historico, movendo a atual para o avanco (O(1)). Retorna 1 ou 0. */
int player_anterior(t_player *p);

/* Avanca para o topo do avanco, movendo a atual para o historico (O(1)). Retorna 1 ou 0. */
int player_avancar(t_player *p);

/* Retorna a musica atual, ou NULL se nao houver musica ou p == NULL (O(1)). */
t_musica *player_atual(const t_player *p);

/* Libera pilhas, fila e player, sem liberar as musicas. Aceita NULL. */
void player_destruir(t_player *p);

/* Enfileira m no fim da fila de proximas (O(1)), permitindo duplicatas. Retorna 1 ou 0. */
int player_enfileirar(t_player *p, t_musica *m);

/* Consulta a frente da fila sem remover (O(1)). Retorna NULL se vazia ou p == NULL. */
t_musica *player_proxima(const t_player *p);

/* Reproduz a frente da fila e retira uma entrada. Retorna 1 ou 0 se vazia/erro. */
int player_proximo(t_player *p);

#endif
