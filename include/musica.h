#ifndef MUSICA_H
#define MUSICA_H

typedef struct musica {
    int id;
    char titulo[80];
    char artista[80];
    int duracao;
} t_musica;

/* Aloca uma musica e copia titulo/artista com '\0'. Retorna NULL se dados invalidos ou sem memoria. */
t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao);

/* Libera a musica alocada por musica_criar (aceita NULL e funciona como callback da LSE). */
void musica_destruir(void *carga);

#endif
