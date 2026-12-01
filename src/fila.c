#include "fila.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

struct fila {
    t_lse *lista;
};

t_fila *fila_criar(void) {
    t_fila *fila = malloc(sizeof(t_fila));
    if (fila == NULL) {
        return NULL;
    }

    fila->lista = lse_criar();
    if (fila->lista == NULL) {
        free(fila);
        return NULL;
    }

    return fila;
}

int fila_enfileirar(t_fila *fila, void *carga) {
    if (fila == NULL) {
        return 0;
    }
    return lse_inserir_fim(fila->lista, carga);
}

void *fila_desenfileirar(t_fila *fila) {
    if (fila == NULL) {
        return NULL;
    }
    return lse_remover_inicio(fila->lista);
}

void *fila_frente(const t_fila *fila) {
    if (fila == NULL) {
        return NULL;
    }
    return lse_primeiro(fila->lista);
}

void fila_destruir(t_fila *fila, void (*destruir_carga)(void *)) {
    if (fila == NULL) {
        return;
    }
    lse_destruir(fila->lista, destruir_carga);
    free(fila);
}
