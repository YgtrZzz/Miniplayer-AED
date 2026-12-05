#include "persistencia.h"
#include "musica.h"
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Contexto privado temporario para o callback de lse_percorrer (sequencial, nao reentrante). */
typedef struct {
    FILE *arquivo;
    int erro;
} t_ctx_salvar;

static t_ctx_salvar ctx_salvar;

/* Valida campo de texto: 1 a 79 bytes, sem ';', '\r' ou '\n'. */
static int campo_texto_valido(const char *s) {
    if (s == NULL) {
        return 0;
    }

    size_t len = 0;
    while (len < 80 && s[len] != '\0') {
        if (s[len] == ';' || s[len] == '\r' || s[len] == '\n') {
            return 0;
        }
        len++;
    }

    if (len == 0 || len >= 80) {
        return 0;
    }
    return 1;
}

static int musica_valida_para_salvar(const t_musica *m) {
    if (m == NULL) {
        return 0;
    }
    if (m->duracao < 0) {
        return 0;
    }
    if (!campo_texto_valido(m->titulo) || !campo_texto_valido(m->artista)) {
        return 0;
    }
    return 1;
}

static void validar_registro_cb(void *carga) {
    if (ctx_salvar.erro != 0) {
        return;
    }
    if (!musica_valida_para_salvar((const t_musica *)carga)) {
        ctx_salvar.erro = 1;
    }
}

static void escrever_registro_cb(void *carga) {
    if (ctx_salvar.erro != 0) {
        return;
    }
    const t_musica *m = (const t_musica *)carga;
    if (fprintf(ctx_salvar.arquivo, "%d;%s;%s;%d\n",
                m->id, m->titulo, m->artista, m->duracao) < 0) {
        ctx_salvar.erro = 1;
    }
}

/* Converte inteiro decimal sem espacos usando strtol e verifica faixa de int. */
static int ler_inteiro(const char *s, int *saida) {
    if (s == NULL || s[0] == '\0') {
        return 0;
    }

    size_t inicio = 0;
    if (s[0] == '+' || s[0] == '-') {
        inicio = 1;
    }
    if (s[inicio] < '0' || s[inicio] > '9') {
        return 0;
    }

    for (size_t i = inicio; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return 0;
        }
    }

    errno = 0;
    char *fim = NULL;
    long valor = strtol(s, &fim, 10);
    if (errno == ERANGE || fim == s || *fim != '\0') {
        return 0;
    }
    if (valor < INT_MIN || valor > INT_MAX) {
        return 0;
    }

    *saida = (int)valor;
    return 1;
}

/* Le uma linha com fgetc. Retorna: 1 = linha valida, 0 = EOF limpo, -1 = erro. */
static int ler_linha(FILE *f, char *buf, size_t cap) {
    size_t n = 0;
    int ch = fgetc(f);

    if (ch == EOF) {
        if (ferror(f)) {
            return -1;
        }
        return 0;
    }

    while (ch != EOF && ch != '\n') {
        if (ch == '\0') {
            return -1;
        }
        if (n + 1 >= cap) {
            return -1;
        }
        buf[n] = (char)ch;
        n++;
        ch = fgetc(f);
    }

    if (ch == EOF && ferror(f)) {
        return -1;
    }

    /* Aceita CRLF: remove um '\r' imediatamente antes de '\n'. */
    if (ch == '\n' && n > 0 && buf[n - 1] == '\r') {
        n--;
    }

    /* Rejeita linha vazia (ex.: "\n" ou "\r\n"). */
    if (n == 0) {
        return -1;
    }

    buf[n] = '\0';
    return 1;
}

static t_musica *interpretar_linha(char *linha) {
    char *p1 = strchr(linha, ';');
    if (p1 == NULL) {
        return NULL;
    }
    *p1 = '\0';

    char *p2 = strchr(p1 + 1, ';');
    if (p2 == NULL) {
        return NULL;
    }
    *p2 = '\0';

    char *p3 = strchr(p2 + 1, ';');
    if (p3 == NULL) {
        return NULL;
    }
    *p3 = '\0';

    /* Rejeita campos extras (quarto ';'). */
    if (strchr(p3 + 1, ';') != NULL) {
        return NULL;
    }

    const char *campo_id = linha;
    const char *campo_titulo = p1 + 1;
    const char *campo_artista = p2 + 1;
    const char *campo_duracao = p3 + 1;

    int id = 0;
    int duracao = 0;
    if (!ler_inteiro(campo_id, &id) || !ler_inteiro(campo_duracao, &duracao)) {
        return NULL;
    }
    if (duracao < 0) {
        return NULL;
    }
    if (!campo_texto_valido(campo_titulo) || !campo_texto_valido(campo_artista)) {
        return NULL;
    }

    return musica_criar(id, campo_titulo, campo_artista, duracao);
}

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') {
        return 0;
    }

    /* Valida todos os registros antes de abrir com "w" para nao truncar arquivo existente. */
    ctx_salvar.arquivo = NULL;
    ctx_salvar.erro = 0;
    lse_percorrer(biblioteca, validar_registro_cb);
    if (ctx_salvar.erro != 0) {
        return 0;
    }

    FILE *f = fopen(caminho, "w");
    if (f == NULL) {
        return 0;
    }

    ctx_salvar.arquivo = f;
    ctx_salvar.erro = 0;
    lse_percorrer(biblioteca, escrever_registro_cb);
    ctx_salvar.arquivo = NULL;

    if (ferror(f)) {
        ctx_salvar.erro = 1;
    }
    if (fclose(f) != 0) {
        ctx_salvar.erro = 1;
    }

    if (ctx_salvar.erro != 0) {
        return 0;
    }
    return 1;
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') {
        return NULL;
    }

    FILE *f = fopen(caminho, "r");
    if (f == NULL) {
        return NULL;
    }

    t_lse *lista = lse_criar();
    if (lista == NULL) {
        fclose(f);
        return NULL;
    }

    char linha[256];
    int status = ler_linha(f, linha, sizeof(linha));
    while (status == 1) {
        t_musica *m = interpretar_linha(linha);
        if (m == NULL) {
            fclose(f);
            lse_destruir(lista, musica_destruir);
            return NULL;
        }

        if (lse_inserir_fim(lista, m) == 0) {
            musica_destruir(m);
            fclose(f);
            lse_destruir(lista, musica_destruir);
            return NULL;
        }

        status = ler_linha(f, linha, sizeof(linha));
    }

    if (status < 0 || ferror(f)) {
        fclose(f);
        lse_destruir(lista, musica_destruir);
        return NULL;
    }

    if (fclose(f) != 0) {
        lse_destruir(lista, musica_destruir);
        return NULL;
    }

    return lista;
}
