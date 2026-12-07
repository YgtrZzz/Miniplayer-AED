#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"

static int comparar_id(const void *carga, const void *chave) {
    const t_musica *m = carga;
    int id = *(const int *)chave;
    if (m->id < id) {
        return -1;
    }
    if (m->id > id) {
        return 1;
    }
    return 0;
}

static int pos_dup;
static const int ids_dup[3] = {7, 7, 9};
static const char *titulos_dup[3] = {"Original", "Acustico", "Final"};

static void conferir_duplicatas(void *carga) {
    const t_musica *m = carga;
    assert(m != NULL && pos_dup < 3);
    assert(m->id == ids_dup[pos_dup]);
    assert(strcmp(m->titulo, titulos_dup[pos_dup]) == 0);
    pos_dup++;
}

/* M09: demonstracao integrada da biblioteca (dona das musicas) com o player (pilhas + fila). */
static void teste_m09_demonstracao(void) {
    t_lse *biblioteca = lse_criar();
    assert(biblioteca != NULL);

    t_musica *m1 = musica_criar(1, "Aquarela", "Toquinho", 240);
    t_musica *m2 = musica_criar(2, "Asa Branca", "Luiz Gonzaga", 180);
    t_musica *m3 = musica_criar(3, "Garota de Ipanema", "Tom Jobim", 210);
    assert(m1 != NULL && m2 != NULL && m3 != NULL);
    assert(lse_inserir_fim(biblioteca, m1) == 1);
    assert(lse_inserir_fim(biblioteca, m2) == 1);
    assert(lse_inserir_fim(biblioteca, m3) == 1);

    t_player *player = player_criar();
    assert(player != NULL);

    /* Busca referencias na biblioteca e executa a simulacao da M09 */
    int id1 = 1, id2 = 2, id3 = 3;
    t_musica *a = lse_buscar(biblioteca, &id1, comparar_id);
    t_musica *b = lse_buscar(biblioteca, &id2, comparar_id);
    t_musica *c = lse_buscar(biblioteca, &id3, comparar_id);
    assert(a == m1 && b == m2 && c == m3);

    assert(player_reproduzir(player, a) == 1);
    printf("Reproduzindo: %s\n", player_atual(player)->titulo);

    assert(player_enfileirar(player, b) == 1);
    assert(player_enfileirar(player, c) == 1);
    printf("Proxima na fila: %s\n", player_proxima(player)->titulo);

    assert(player_proximo(player) == 1 && player_atual(player) == b);
    printf("Proximo -> %s\n", player_atual(player)->titulo);

    assert(player_anterior(player) == 1 && player_atual(player) == a);
    printf("Anterior -> %s (proxima continua: %s)\n",
           player_atual(player)->titulo, player_proxima(player)->titulo);

    assert(player_proximo(player) == 1 && player_atual(player) == c);
    assert(player_avancar(player) == 0 && player_proxima(player) == NULL);
    printf("Proximo -> %s (avanco limpo e fila vazia)\n", player_atual(player)->titulo);

    /* Destroi o player antes de liberar as musicas da biblioteca */
    player_destruir(player);
    assert(m1->id == 1 && m2->id == 2 && m3->id == 3);
    lse_destruir(biblioteca, musica_destruir);
}

/* M11: teste proprio de casos limite (arquivo invalido preserva sessao; recarga com IDs duplicados). */
static void teste_m11_casos_limite(void) {
    const char *arq_invalido = "build/m11_invalido.txt";
    const char *arq_dup = "build/m11_duplicatas.txt";

    t_lse *biblioteca = lse_criar();
    assert(biblioteca != NULL);
    t_musica *m1 = musica_criar(10, "Faixa 10", "Artista 1", 100);
    t_musica *m2 = musica_criar(20, "Faixa 20", "Artista 2", 200);
    t_musica *m3 = musica_criar(30, "Faixa 30", "Artista 3", 300);
    assert(m1 != NULL && m2 != NULL && m3 != NULL);
    assert(lse_inserir_fim(biblioteca, m1) == 1);
    assert(lse_inserir_fim(biblioteca, m2) == 1);
    assert(lse_inserir_fim(biblioteca, m3) == 1);

    /* Monta sessao com atual, historico, avanco e fila preenchidos */
    t_player *player = player_criar();
    assert(player != NULL);
    assert(player_reproduzir(player, m1) == 1);
    assert(player_reproduzir(player, m2) == 1);
    assert(player_reproduzir(player, m3) == 1);
    assert(player_anterior(player) == 1 && player_atual(player) == m2);
    assert(player_enfileirar(player, m1) == 1);

    /* Gera arquivo invalido (segunda linha com duracao negativa) */
    FILE *f = fopen(arq_invalido, "w");
    assert(f != NULL);
    fputs("1;Valida;Artista;120\n2;Invalida;Artista;-5\n", f);
    assert(fclose(f) == 0);

    /* Falha ao carregar arquivo invalido ou inexistente nao altera a sessao ativa */
    assert(biblioteca_carregar(arq_invalido) == NULL);
    assert(biblioteca_carregar("build/m11_nao_existe.txt") == NULL);
    assert(lse_tamanho(biblioteca) == 3);
    assert(player_atual(player) == m2);
    assert(player_proxima(player) == m1);
    assert(player_anterior(player) == 1 && player_atual(player) == m1);
    assert(player_avancar(player) == 1 && player_atual(player) == m2);
    assert(player_avancar(player) == 1 && player_atual(player) == m3);
    assert(player_proximo(player) == 1 && player_atual(player) == m1);
    assert(player_proxima(player) == NULL);

    /* Prepara arquivo valido com IDs duplicados e faz troca segura da sessao */
    t_lse *bib_dup = lse_criar();
    assert(bib_dup != NULL);
    t_musica *d1 = musica_criar(7, "Original", "Banda X", 120);
    t_musica *d2 = musica_criar(7, "Acustico", "Banda X", 150);
    t_musica *d3 = musica_criar(9, "Final", "Banda Y", 180);
    assert(d1 != NULL && d2 != NULL && d3 != NULL);
    assert(lse_inserir_fim(bib_dup, d1) == 1);
    assert(lse_inserir_fim(bib_dup, d2) == 1);
    assert(lse_inserir_fim(bib_dup, d3) == 1);
    assert(biblioteca_salvar(bib_dup, arq_dup) == 1);
    lse_destruir(bib_dup, musica_destruir);

    t_lse *nova_bib = biblioteca_carregar(arq_dup);
    assert(nova_bib != NULL);
    t_player *novo_player = player_criar();
    assert(novo_player != NULL);

    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);
    biblioteca = nova_bib;
    player = novo_player;

    /* Confere ordem preservada, busca pela primeira ocorrencia e player vazio */
    assert(lse_tamanho(biblioteca) == 3);
    pos_dup = 0;
    lse_percorrer(biblioteca, conferir_duplicatas);
    assert(pos_dup == 3);

    int id7 = 7;
    t_musica *encontrada = lse_buscar(biblioteca, &id7, comparar_id);
    assert(encontrada != NULL);
    assert(strcmp(encontrada->titulo, "Original") == 0 && encontrada->duracao == 120);

    assert(player_atual(player) == NULL && player_proxima(player) == NULL);
    assert(player_anterior(player) == 0 && player_avancar(player) == 0);
    assert(player_proximo(player) == 0);
    assert(player_reproduzir(player, encontrada) == 1);
    assert(player_atual(player) == encontrada);

    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);

    assert(remove(arq_invalido) == 0);
    assert(remove(arq_dup) == 0);
}

int main(void) {
    teste_m09_demonstracao();
    teste_m11_casos_limite();
    puts("test_miniplayer: OK");
    return 0;
}
