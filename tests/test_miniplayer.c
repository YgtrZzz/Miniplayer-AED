#include <assert.h>
#include <stdio.h>
#include "lse.h"
#include "musica.h"
#include "player.h"

static int comparar_id(const void *carga, const void *chave) {
    const t_musica *m = carga;
    int id = *(const int *)chave;
    return (m->id > id) - (m->id < id);
}

/* M09: demonstracao integrada da biblioteca (dona das musicas) com o player (pilhas + fila). */
int main(void) {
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

    puts("test_miniplayer: OK");
    return 0;
}
