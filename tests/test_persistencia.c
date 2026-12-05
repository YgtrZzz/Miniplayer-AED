#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"

#define ARQ_PROPRIO "build/m10_proprio.txt"

static void gravar_bruto(const char *caminho, const char *texto) {
    FILE *f = fopen(caminho, "wb");
    assert(f != NULL);
    assert(fputs(texto, f) >= 0);
    assert(fclose(f) == 0);
}

static void imprimir_musica(void *carga) {
    const t_musica *m = carga;
    printf("  [%d] %s - %s (%ds)\n", m->id, m->titulo, m->artista, m->duracao);
}

/* Teste proprio da M10: bordas de formato e troca segura de biblioteca com player. */
static void teste_bordas_formato(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);

    /* Caminho vazio rejeitado */
    assert(biblioteca_salvar(l, "") == 0);
    assert(biblioteca_carregar("") == NULL);

    /* ID negativo, duracao 0 e texto de exatamente 79 bytes */
    char tit79[80];
    memset(tit79, 'T', 79);
    tit79[79] = '\0';
    t_musica *m = musica_criar(-42, tit79, "Artista", 0);
    assert(m != NULL && lse_inserir_fim(l, m) == 1);
    assert(biblioteca_salvar(l, ARQ_PROPRIO) == 1);
    lse_destruir(l, musica_destruir);

    t_lse *carregada = biblioteca_carregar(ARQ_PROPRIO);
    assert(carregada != NULL && lse_tamanho(carregada) == 1);
    t_musica *primeira = lse_primeiro(carregada);
    assert(primeira->id == -42 && primeira->duracao == 0);
    assert(strcmp(primeira->titulo, tit79) == 0);
    assert(strcmp(primeira->artista, "Artista") == 0);
    lse_destruir(carregada, musica_destruir);

    /* Texto de 80 bytes rejeitado sem truncar e espacos nos numeros rejeitados */
    char linha80[128];
    strcpy(linha80, "1;");
    memset(linha80 + 2, 'X', 80);
    strcpy(linha80 + 82, ";Artista;10\n");
    gravar_bruto(ARQ_PROPRIO, linha80);
    assert(biblioteca_carregar(ARQ_PROPRIO) == NULL);

    gravar_bruto(ARQ_PROPRIO, " 1;A;B;10\n");
    assert(biblioteca_carregar(ARQ_PROPRIO) == NULL);

    gravar_bruto(ARQ_PROPRIO, "1;A;B; 10\n");
    assert(biblioteca_carregar(ARQ_PROPRIO) == NULL);

    /* Carga NULL na biblioteca rejeitada antes de truncar arquivo */
    gravar_bruto(ARQ_PROPRIO, "ok\n");
    l = lse_criar();
    assert(l != NULL && lse_inserir_fim(l, NULL) == 1);
    assert(biblioteca_salvar(l, ARQ_PROPRIO) == 0);
    lse_destruir(l, NULL);

    FILE *f = fopen(ARQ_PROPRIO, "r");
    char buf[32];
    assert(f != NULL && fgets(buf, sizeof(buf), f) != NULL && strcmp(buf, "ok\n") == 0);
    assert(fclose(f) == 0);
    assert(remove(ARQ_PROPRIO) == 0);
}

static void teste_troca_segura_com_player(void) {
    /* Sessao antiga com biblioteca e player ativos */
    t_lse *bib = lse_criar();
    t_player *player = player_criar();
    assert(bib != NULL && player != NULL);

    t_musica *m1 = musica_criar(1, "Antiga", "Banda", 120);
    assert(m1 != NULL && lse_inserir_fim(bib, m1) == 1);
    assert(player_reproduzir(player, m1) == 1);

    /* Falha ao carregar preserva biblioteca e player antigos */
    assert(biblioteca_carregar("build/nao_existe_m10.txt") == NULL);
    assert(player_atual(player) == m1 && lse_tamanho(bib) == 1);

    /* Prepara arquivo com nova biblioteca */
    t_lse *temp = lse_criar();
    t_musica *n1 = musica_criar(10, "Nova 1", "Artista 1", 200);
    t_musica *n2 = musica_criar(20, "Nova 2", "Artista 2", 180);
    assert(temp && n1 && n2);
    assert(lse_inserir_fim(temp, n1) == 1 && lse_inserir_fim(temp, n2) == 1);
    assert(biblioteca_salvar(temp, ARQ_PROPRIO) == 1);
    lse_destruir(temp, musica_destruir);

    /* Troca segura: carrega nova biblioteca e cria novo player antes de descartar antigos */
    t_lse *nova_bib = biblioteca_carregar(ARQ_PROPRIO);
    t_player *novo_player = player_criar();
    assert(nova_bib != NULL && novo_player != NULL);

    player_destruir(player);
    lse_destruir(bib, musica_destruir);
    bib = nova_bib;
    player = novo_player;

    assert(lse_tamanho(bib) == 2);
    assert(player_reproduzir(player, lse_primeiro(bib)) == 1);
    assert(player_atual(player)->id == 10);

    /* Encerramento seguro: destruir player antes da biblioteca */
    player_destruir(player);
    lse_destruir(bib, musica_destruir);
    assert(remove(ARQ_PROPRIO) == 0);
}

/* Demonstracao em duas execucoes: "salvar <arq>" e depois "carregar <arq>". */
static int demo_salvar(const char *caminho) {
    t_lse *bib = lse_criar();
    assert(bib != NULL);
    t_musica *m1 = musica_criar(1, "Aquarela", "Toquinho", 240);
    t_musica *m2 = musica_criar(2, "Asa Branca", "Luiz Gonzaga", 180);
    assert(m1 && m2 && lse_inserir_fim(bib, m1) == 1 && lse_inserir_fim(bib, m2) == 1);

    if (biblioteca_salvar(bib, caminho) == 0) {
        lse_destruir(bib, musica_destruir);
        return 1;
    }
    printf("Execucao 1: salvas %d musicas em %s\n", lse_tamanho(bib), caminho);
    lse_destruir(bib, musica_destruir);
    return 0;
}

static int demo_carregar(const char *caminho) {
    t_lse *bib = biblioteca_carregar(caminho);
    if (bib == NULL) {
        return 1;
    }
    t_player *player = player_criar();
    assert(player != NULL);

    printf("Execucao 2: carregadas %d musicas de %s\n", lse_tamanho(bib), caminho);
    lse_percorrer(bib, imprimir_musica);

    if (lse_primeiro(bib) != NULL) {
        assert(player_reproduzir(player, lse_primeiro(bib)) == 1);
        printf("Reproduzindo apos recarregar: %s\n", player_atual(player)->titulo);
    }

    player_destruir(player);
    lse_destruir(bib, musica_destruir);
    return 0;
}

int main(int argc, char **argv) {
    if (argc == 3 && strcmp(argv[1], "salvar") == 0) {
        return demo_salvar(argv[2]);
    }
    if (argc == 3 && strcmp(argv[1], "carregar") == 0) {
        return demo_carregar(argv[2]);
    }

    teste_bordas_formato();
    teste_troca_segura_com_player();
    puts("test_persistencia: OK");
    return 0;
}
