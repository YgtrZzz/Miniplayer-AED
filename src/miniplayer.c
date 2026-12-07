#include "miniplayer.h"
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int indice_listagem;
static int id_procurado;
static int ocorrencias_id;

void miniplayer_exibir_apresentacao(void) {
    puts("MiniPlayer - projeto progressivo ICC002");
    puts("Integracao de biblioteca (LSE), player (pilhas + fila) e persistencia.");
}

static int comparar_musica_por_id(const void *carga, const void *chave) {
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

static void exibir_musica(const t_musica *m) {
    printf("ID: %d | Titulo: %s | Artista: %s | Duracao: %ds\n",
           m->id, m->titulo, m->artista, m->duracao);
}

static void listar_musica_cb(void *carga) {
    const t_musica *m = carga;
    indice_listagem++;
    printf("[%d] ", indice_listagem);
    exibir_musica(m);
}

static void localizar_duplicatas_cb(void *carga) {
    const t_musica *m = carga;
    indice_listagem++;
    if (m->id == id_procurado) {
        ocorrencias_id++;
        printf("[%d] ", indice_listagem);
        exibir_musica(m);
    }
}

/* Le uma linha de stdin. Retorna 1 (ok), 0 (EOF/erro) ou -1 (linha excedeu o limite). */
static int ler_linha_stdin(char *buf, size_t tam) {
    if (fgets(buf, (int)tam, stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        len--;
        if (len > 0 && buf[len - 1] == '\r') {
            buf[len - 1] = '\0';
        }
        return 1;
    }

    int ch = fgetc(stdin);
    if (ch == '\n' || ch == EOF) {
        if (len > 0 && buf[len - 1] == '\r') {
            buf[len - 1] = '\0';
        }
        return 1;
    }

    while (ch != '\n' && ch != EOF) {
        ch = fgetc(stdin);
    }
    return -1;
}

/* Converte texto decimal sem espacos para int, verificando faixa. */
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

/* Retorna 1 (ok), 0 (EOF) ou -1 (valor invalido). */
static int ler_campo_inteiro(const char *prompt, int *saida) {
    char buf[64];
    printf("%s", prompt);
    int st = ler_linha_stdin(buf, sizeof(buf));
    if (st == 0) {
        return 0;
    }
    if (st < 0 || !ler_inteiro(buf, saida)) {
        puts("Valor inteiro invalido.");
        return -1;
    }
    return 1;
}

/* Valida campo textual compativel com musica.h e formato M10 (1..79 bytes, sem ';'). */
static int texto_musica_valido(const char *s) {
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

static void exibir_menu(void) {
    puts("");
    puts("=== MiniPlayer ===");
    puts("1 - Cadastrar musica");
    puts("2 - Listar musicas");
    puts("3 - Localizar musica por ID");
    puts("4 - Reproduzir musica por ID");
    puts("5 - Consultar musica atual");
    puts("6 - Enfileirar musica por ID");
    puts("7 - Consultar proxima da fila");
    puts("8 - Proximo (consumir fila)");
    puts("9 - Anterior (historico)");
    puts("10 - Avancar");
    puts("11 - Salvar biblioteca");
    puts("12 - Carregar biblioteca");
    puts("0 - Sair");
    printf("Opcao: ");
}

static int acao_cadastrar(t_lse *biblioteca) {
    int id = 0;
    int duracao = 0;
    char titulo[256];
    char artista[256];

    int st = ler_campo_inteiro("ID: ", &id);
    if (st == 0) {
        return 0;
    }
    if (st < 0) {
        return 1;
    }

    printf("Titulo: ");
    st = ler_linha_stdin(titulo, sizeof(titulo));
    if (st == 0) {
        return 0;
    }
    if (st < 0 || !texto_musica_valido(titulo)) {
        puts("Titulo invalido (use 1 a 79 caracteres, sem ';').");
        return 1;
    }

    printf("Artista: ");
    st = ler_linha_stdin(artista, sizeof(artista));
    if (st == 0) {
        return 0;
    }
    if (st < 0 || !texto_musica_valido(artista)) {
        puts("Artista invalido (use 1 a 79 caracteres, sem ';').");
        return 1;
    }

    st = ler_campo_inteiro("Duracao (segundos): ", &duracao);
    if (st == 0) {
        return 0;
    }
    if (st < 0) {
        return 1;
    }
    if (duracao < 0) {
        puts("Duracao invalida (use inteiro >= 0).");
        return 1;
    }

    int id_ja_existe = lse_buscar(biblioteca, &id, comparar_musica_por_id) != NULL;

    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL) {
        puts("Erro ao criar musica.");
        return 1;
    }
    if (lse_inserir_fim(biblioteca, m) == 0) {
        musica_destruir(m);
        puts("Erro de memoria ao inserir musica na biblioteca.");
        return 1;
    }

    puts("Musica cadastrada com sucesso.");
    if (id_ja_existe) {
        puts("Aviso: ID duplicado na biblioteca; busca por ID usa a primeira ocorrencia.");
    }
    return 1;
}

static void acao_listar(const t_lse *biblioteca) {
    int total = lse_tamanho(biblioteca);
    if (total == 0) {
        puts("Biblioteca vazia.");
        return;
    }
    printf("Biblioteca (%d musicas):\n", total);
    indice_listagem = 0;
    lse_percorrer(biblioteca, listar_musica_cb);
}

static int acao_localizar(const t_lse *biblioteca) {
    int id = 0;
    int st = ler_campo_inteiro("ID para localizar: ", &id);
    if (st == 0) {
        return 0;
    }
    if (st < 0) {
        return 1;
    }

    t_musica *primeira = lse_buscar(biblioteca, &id, comparar_musica_por_id);
    if (primeira == NULL) {
        printf("Musica com ID %d nao encontrada.\n", id);
        return 1;
    }

    indice_listagem = 0;
    id_procurado = id;
    ocorrencias_id = 0;
    lse_percorrer(biblioteca, localizar_duplicatas_cb);

    if (ocorrencias_id > 1) {
        printf("Encontradas %d musicas com ID %d (distinguidas pela posicao na lista). Reproduzir/enfileirar usam a primeira ocorrencia.\n",
               ocorrencias_id, id);
    }
    return 1;
}

static int acao_reproduzir(const t_lse *biblioteca, t_player *player) {
    int id = 0;
    int st = ler_campo_inteiro("ID para reproduzir: ", &id);
    if (st == 0) {
        return 0;
    }
    if (st < 0) {
        return 1;
    }

    t_musica *m = lse_buscar(biblioteca, &id, comparar_musica_por_id);
    if (m == NULL) {
        printf("Musica com ID %d nao encontrada.\n", id);
        return 1;
    }
    if (player_reproduzir(player, m) == 0) {
        puts("Erro ao reproduzir musica.");
        return 1;
    }

    printf("Reproduzindo -> ");
    exibir_musica(player_atual(player));
    return 1;
}

static int acao_enfileirar(const t_lse *biblioteca, t_player *player) {
    int id = 0;
    int st = ler_campo_inteiro("ID para enfileirar: ", &id);
    if (st == 0) {
        return 0;
    }
    if (st < 0) {
        return 1;
    }

    t_musica *m = lse_buscar(biblioteca, &id, comparar_musica_por_id);
    if (m == NULL) {
        printf("Musica com ID %d nao encontrada.\n", id);
        return 1;
    }
    if (player_enfileirar(player, m) == 0) {
        puts("Erro ao enfileirar musica.");
        return 1;
    }

    printf("Enfileirada -> ");
    exibir_musica(m);
    return 1;
}

static int acao_salvar(const t_lse *biblioteca) {
    char caminho[256];
    printf("Caminho para salvar (Enter para biblioteca.txt): ");
    int st = ler_linha_stdin(caminho, sizeof(caminho));
    if (st == 0) {
        return 0;
    }
    if (st < 0) {
        puts("Caminho muito longo.");
        return 1;
    }

    const char *alvo = caminho;
    if (caminho[0] == '\0') {
        alvo = "biblioteca.txt";
    }

    if (biblioteca_salvar(biblioteca, alvo) == 0) {
        printf("Erro ao salvar biblioteca em %s.\n", alvo);
        return 1;
    }

    printf("Biblioteca salva em %s (%d musicas).\n", alvo, lse_tamanho(biblioteca));
    return 1;
}

int miniplayer_executar(void) {
    t_lse *biblioteca = lse_criar();
    if (biblioteca == NULL) {
        puts("Erro de memoria ao criar biblioteca.");
        return 1;
    }

    t_player *player = player_criar();
    if (player == NULL) {
        lse_destruir(biblioteca, musica_destruir);
        puts("Erro de memoria ao criar player.");
        return 1;
    }

    int executando = 1;
    while (executando) {
        char linha[64];
        int opcao = -1;

        exibir_menu();
        int st = ler_linha_stdin(linha, sizeof(linha));
        if (st == 0) {
            puts("");
            break;
        }
        if (st < 0 || !ler_inteiro(linha, &opcao)) {
            puts("Opcao invalida.");
            continue;
        }

        switch (opcao) {
            case 1:
                executando = acao_cadastrar(biblioteca);
                break;
            case 2:
                acao_listar(biblioteca);
                break;
            case 3:
                executando = acao_localizar(biblioteca);
                break;
            case 4:
                executando = acao_reproduzir(biblioteca, player);
                break;
            case 5: {
                t_musica *atual = player_atual(player);
                if (atual == NULL) {
                    puts("Nenhuma musica em reproducao.");
                } else {
                    printf("Atual -> ");
                    exibir_musica(atual);
                }
                break;
            }
            case 6:
                executando = acao_enfileirar(biblioteca, player);
                break;
            case 7: {
                t_musica *prox = player_proxima(player);
                if (prox == NULL) {
                    puts("Fila de reproducao vazia.");
                } else {
                    printf("Proxima na fila -> ");
                    exibir_musica(prox);
                }
                break;
            }
            case 8:
                if (player_proximo(player) == 0) {
                    puts("Fila de reproducao vazia.");
                } else {
                    printf("Proximo -> ");
                    exibir_musica(player_atual(player));
                }
                break;
            case 9:
                if (player_anterior(player) == 0) {
                    puts("Historico vazio.");
                } else {
                    printf("Anterior -> ");
                    exibir_musica(player_atual(player));
                }
                break;
            case 10:
                if (player_avancar(player) == 0) {
                    puts("Nao ha musica para avancar.");
                } else {
                    printf("Avancar -> ");
                    exibir_musica(player_atual(player));
                }
                break;
            case 11:
                executando = acao_salvar(biblioteca);
                break;
            case 12: {
                char caminho[256];
                printf("Caminho para carregar (Enter para biblioteca.txt): ");
                st = ler_linha_stdin(caminho, sizeof(caminho));
                if (st == 0) {
                    executando = 0;
                    break;
                }
                if (st < 0) {
                    puts("Caminho muito longo. Sessao atual preservada.");
                    break;
                }

                const char *alvo = caminho;
                if (caminho[0] == '\0') {
                    alvo = "biblioteca.txt";
                }

                /* Prepara nova biblioteca e novo player vazio antes de substituir os antigos. */
                t_lse *nova_bib = biblioteca_carregar(alvo);
                if (nova_bib == NULL) {
                    printf("Erro ao carregar %s. Sessao atual preservada.\n", alvo);
                    break;
                }

                t_player *novo_player = player_criar();
                if (novo_player == NULL) {
                    lse_destruir(nova_bib, musica_destruir);
                    puts("Erro de memoria ao iniciar player. Sessao atual preservada.");
                    break;
                }

                player_destruir(player);
                lse_destruir(biblioteca, musica_destruir);
                biblioteca = nova_bib;
                player = novo_player;
                printf("Biblioteca carregada de %s (%d musicas). Sessao reiniciada.\n",
                       alvo, lse_tamanho(biblioteca));
                break;
            }
            case 0:
                puts("Encerrando MiniPlayer.");
                executando = 0;
                break;
            default:
                puts("Opcao invalida.");
                break;
        }
    }

    /* Destroi o player antes da biblioteca, pois o player apenas empresta referencias. */
    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);
    return 0;
}
