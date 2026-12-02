#ifndef LSE_H
#define LSE_H

/* Representacao opaca: t_elem e campos de t_lse ficam em lse.c. */
typedef struct lse t_lse;
typedef int (*t_comparador)(const void *carga, const void *chave);
typedef void (*t_lse_visitar)(void *carga);

/* Cria uma lista vazia. Retorna NULL se faltar memoria. Liberar com lse_destruir. */
t_lse *lse_criar(void);

/* Retorna a quantidade de nos da lista (0 se lista == NULL). */
int lse_tamanho(const t_lse *lista);

/* Consulta a carga do primeiro no sem remover. Retorna NULL se vazia ou lista == NULL. */
void *lse_primeiro(const t_lse *lista);

/* Percorre a lista do inicio ao fim chamando visitar(carga). Ignora lista ou visitar NULL. */
void lse_percorrer(const t_lse *lista, t_lse_visitar visitar);

/* Insere carga no inicio (O(1)) sem copia-la (aceita carga NULL). Retorna 1 ou 0 em erro. */
int lse_inserir_inicio(t_lse *lista, void *carga);

/* Insere carga no fim (O(1) com ponteiro fim) sem copia-la. Retorna 1 ou 0 em erro. */
int lse_inserir_fim(t_lse *lista, void *carga);

/* Remove o primeiro no e devolve a carga sem libera-la. Retorna NULL se vazia ou NULL. */
void *lse_remover_inicio(t_lse *lista);

/* Busca a primeira carga com comparar(carga, chave) == 0. Retorna NULL se nao achar ou NULL. */
void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar);

/* Remove o primeiro no com comparar(carga, chave) == 0, libera so o no e devolve a carga.
   Retorna NULL se nao achar ou se lista/comparar forem NULL (lista inalterada). */
void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar);

/* Insere mantendo a ordem de comparar(existente, nova), com empates estaveis. Retorna 1 ou 0. */
int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar);

/* Libera todos os nos e a lista; chama destruir_carga se nao for NULL. Aceita lista == NULL. */
void lse_destruir(t_lse *lista, void (*destruir_carga)(void *));

#endif
