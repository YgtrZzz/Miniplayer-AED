#ifndef FILA_H
#define FILA_H

/* Tipo opaco: struct fila (com t_lse interna) fica em fila.c. */
typedef struct fila t_fila;

/* Cria uma fila vazia. Retorna NULL se faltar memoria. Liberar com fila_destruir. */
t_fila *fila_criar(void);

/* Enfileira carga no fim (FIFO, O(1) apos M08) sem copia-la. Retorna 1 ou 0 em erro. */
int fila_enfileirar(t_fila *fila, void *carga);

/* Remove e devolve a carga da frente (O(1)) sem libera-la. Retorna NULL se vazia ou NULL. */
void *fila_desenfileirar(t_fila *fila);

/* Consulta a carga da frente sem remover (O(1)). Retorna NULL se vazia ou fila == NULL. */
void *fila_frente(const t_fila *fila);

/* Libera a fila e seus nos (O(n)); chama destruir_carga se nao for NULL. Aceita NULL. */
void fila_destruir(t_fila *fila, void (*destruir_carga)(void *));

#endif
