# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL` (e `fim == NULL`, a partir da M08).
- Com 1 nó, `inicio == fim`; com 1 ou mais nós, `fim` é alcançável a partir de `inicio` e `fim->prox == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

## M01 — Contratos implementados (`musica`)
### `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao)`
- **Pré-condições:** `titulo != NULL`, `artista != NULL` e `duracao >= 0`.
- **Pós-condições:** cria uma nova `t_musica` com os campos preenchidos; copia `titulo` e `artista` (truncando com `'\0'` se passarem de 79 caracteres).
- **Retorno:** ponteiro da música em sucesso; `NULL` se os dados forem inválidos ou faltar memória.
- **Memória:** alocada por `musica_criar`; quem chama deve liberar com `musica_destruir`.
- **Invariantes preservadas:** `titulo` e `artista` terminam com `'\0'`; `duracao >= 0`.
- **Testes associados:** `tests/test_musica.c`.

### `void musica_destruir(void *carga)`
- **Pré-condições:** `carga` é `NULL` ou veio de `musica_criar`.
- **Pós-condições:** libera a `t_musica` (para `NULL`, não faz nada).
- **Retorno:** nenhum (`void`).
- **Memória:** libera apenas a `t_musica` apontada por `carga`.
- **Invariantes preservadas:** sem vazamento da struct `t_musica`.
- **Testes associados:** `tests/test_musica.c`.

## M02 — Contratos implementados (`lse` — lista vazia)
### `t_lse *lse_criar(void)`
- **Pré-condições:** nenhuma.
- **Pós-condições:** cria lista vazia (`inicio == NULL`, `tamanho == 0` e, na M08, `fim == NULL`).
- **Retorno:** ponteiro para `t_lse` em sucesso; `NULL` se faltar memória.
- **Memória:** alocada pela LSE; liberar com `lse_destruir`.
- **Invariantes preservadas:** lista vazia válida.
- **Testes associados:** `missoes/M02/TESTE_INCREMENTAL_M02.c`.

### `int lse_tamanho(const t_lse *lista)`
- **Pré-condições:** nenhuma (`lista` pode ser `NULL`).
- **Pós-condições:** não altera a lista.
- **Retorno:** quantidade de nós; decisão da dupla: retorna `0` se `lista == NULL`.
- **Memória:** só leitura.
- **Invariantes preservadas:** todas.
- **Testes associados:** `missoes/M02/TESTE_INCREMENTAL_M02.c`, `missoes/M03/test_m03.c`.

### `void *lse_primeiro(const t_lse *lista)`
- **Pré-condições:** nenhuma (`lista` pode ser `NULL`).
- **Pós-condições:** não altera a lista.
- **Retorno:** carga do primeiro nó; `NULL` se `lista == NULL` ou vazia (usar `lse_tamanho` para diferenciar de carga `NULL`).
- **Memória:** só leitura.
- **Invariantes preservadas:** todas.
- **Testes associados:** `missoes/M02/TESTE_INCREMENTAL_M02.c`, `missoes/M03/test_m03.c`.

### `void lse_destruir(t_lse *lista, void (*destruir_carga)(void *))` (M02 lista vazia; M03 completa)
- **Pré-condições:** `lista` é `NULL` ou veio de `lse_criar`.
- **Pós-condições:** libera todos os nós e a estrutura `t_lse`; se `destruir_carga != NULL`, chama o callback para cada carga antes de liberar o nó; se `NULL`, não mexe nas cargas.
- **Retorno:** nenhum (`void`); ignora `lista == NULL`.
- **Memória:** LSE libera nós e a estrutura `t_lse`; cargas só são liberadas pelo callback.
- **Invariantes preservadas:** sem vazamento de nós e sem liberar cargas de terceiros indevidamente.
- **Testes associados:** `missoes/M02/TESTE_INCREMENTAL_M02.c`, `missoes/M03/test_m03.c`.

## M03 — Contratos implementados (`lse` — construção e percurso)
### `int lse_inserir_inicio(t_lse *lista, void *carga)`
- **Pré-condições:** `lista != NULL`.
- **Pós-condições:** coloca novo nó no início apontando para o antigo primeiro e soma 1 em `tamanho`. **Decisão:** aceitamos carga `NULL`, pois o nó continua existindo.
- **Retorno:** `1` em sucesso; `0` se `lista == NULL` ou faltar memória (lista intacta).
- **Memória:** LSE aloca só o nó (`t_elem`); a carga continua com quem chamou.
- **Invariantes preservadas:** `inicio`, `fim` (M08) e `tamanho` corretos; sem ciclos.
- **Testes associados:** `missoes/M03/test_m03.c`.

### `void lse_percorrer(const t_lse *lista, t_lse_visitar visitar)`
- **Pré-condições:** o callback `visitar` não deve alterar a estrutura da lista durante o percurso.
- **Pós-condições:** chama `visitar(carga)` do início ao fim. Se lista vazia, `lista == NULL` ou `visitar == NULL`, não faz nada.
- **Retorno:** nenhum (`void`).
- **Memória:** só leitura.
- **Invariantes preservadas:** todas.
- **Testes associados:** `missoes/M03/test_m03.c`.

## M04 — Contratos implementados (`lse` — inserção no fim, busca e remoção)
### `int lse_inserir_fim(t_lse *lista, void *carga)`
- **Pré-condições:** `lista != NULL`.
- **Pós-condições:** insere novo nó no final (`prox == NULL`) e soma 1 em `tamanho`, mantendo a ordem. Aceita carga `NULL`. Custo O(n) na M04 e **O(1)** após a M08.
- **Retorno:** `1` em sucesso; `0` se `lista == NULL` ou faltar memória (lista intacta).
- **Memória:** LSE aloca só o nó; carga guardada por ponteiro sem cópia.
- **Invariantes preservadas:** `inicio`, `fim` (M08), `tamanho` e `ultimo->prox == NULL`.
- **Testes associados:** `missoes/M04/test_m04.c`.

### `void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar)`
- **Pré-condições:** `comparar` não altera cargas nem chave.
- **Pós-condições:** não modifica a lista.
- **Retorno:** primeira carga com `comparar(carga, chave) == 0`; `NULL` se não achar ou se `lista`/`comparar` forem `NULL`.
- **Memória:** só leitura.
- **Invariantes preservadas:** todas.
- **Testes associados:** `missoes/M04/test_m04.c`.

### `void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar)`
- **Pré-condições:** `comparar` não altera cargas nem chave.
- **Pós-condições:** remove apenas o primeiro nó que casa com a chave, religa os ponteiros, diminui `tamanho` em 1 e devolve a carga. Se não achar ou argumentos `NULL`, não muda a lista.
- **Retorno:** carga removida; `NULL` se não achar ou argumentos inválidos.
- **Memória:** libera só o nó (`t_elem`); a carga não é liberada e volta para quem chamou.
- **Invariantes preservadas:** `inicio`, `fim` (M08) e `tamanho` corretos; sem ciclos.
- **Testes associados:** `missoes/M04/test_m04.c`.

### `void *lse_remover_inicio(t_lse *lista)`
- **Pré-condições:** nenhuma (`lista` pode ser `NULL`).
- **Pós-condições:** remove o primeiro nó, avança `inicio` e diminui `tamanho` em 1. Se era o único nó, `inicio` (e `fim` na M08) voltam para `NULL`.
- **Retorno:** carga removida; `NULL` se `lista == NULL` ou vazia.
- **Memória:** libera só o nó; a carga não é liberada.
- **Invariantes preservadas:** `inicio`, `fim` (M08) e `tamanho` corretos.
- **Testes associados:** `missoes/M04/test_m04.c`, `tests/test_lse.c`.

### Ambiguidade do retorno `NULL` (M03/M04)
Como carga `NULL` é aceita (M03), mas `buscar`, `remover` e `remover_inicio` também usam `NULL` para "não encontrado/vazia", não usamos cargas `NULL` nesses testes. Em uma API futura, isso poderia ser resolvido:
1. Retornando `int` (1 achou / 0 não achou) e entregando a carga por ponteiro de saída (`void **saida`).
2. Proibindo carga `NULL` já nas inserções.
3. Oferecendo uma função `lse_contem` ou checando `lse_tamanho` antes.

## M05 — Contratos implementados (`lse` — inserção ordenada)
### `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar)`
- **Pré-condições:** `lista != NULL`, `comparar != NULL`, e a lista já deve estar ordenada pelo mesmo critério (a função não reordena lista bagunçada). O callback recebe `(carga_existente, carga_nova)` sem alterá-las.
- **Pós-condições:** insere o novo nó mantendo a ordenação; em empate (`comparar == 0`), insere **depois** dos iguais já existentes (estável). Soma 1 em `tamanho`. Em erro, não muda a lista.
- **Retorno:** `1` em sucesso; `0` se `lista`/`comparar` forem `NULL` ou faltar memória.
- **Memória:** aloca só o nó e guarda o ponteiro da carga sem copiá-la.
- **Complexidade:** tempo O(1) no melhor caso e O(n) no médio/pior caso; espaço extra O(1).
- **Invariantes preservadas:** `inicio`, `fim` (M08), `tamanho` e ordenação estável mantidos.
- **Testes associados:** `missoes/M05/test_m05.c`.

## M06 — Contratos implementados (`pilha`)
### `t_pilha *pilha_criar(void)`
- **Pré-condições:** nenhuma.
- **Pós-condições:** aloca `t_pilha` e sua `t_lse` interna vazia (`lse_criar`). Se `lse_criar` falhar, libera `t_pilha` antes de retornar `NULL`.
- **Retorno:** ponteiro da pilha em sucesso; `NULL` se faltar memória.
- **Memória:** alocada por `pilha_criar`; quem chama deve liberar com `pilha_destruir`.
- **Complexidade:** O(1).
- **Invariantes preservadas:** `pilha->lista != NULL` (LSE vazia válida).
- **Testes associados:** `missoes/M06/test_m06.c`, `tests/test_pilha.c`.

### `int pilha_empilhar(t_pilha *pilha, void *carga)`
- **Pré-condições:** `pilha != NULL`; na M06 usar `carga != NULL` (não validamos `carga == NULL` na função, conforme enunciado).
- **Pós-condições:** chama `lse_inserir_inicio(pilha->lista, carga)` sem copiar a carga. Em erro, não altera a pilha.
- **Retorno:** `1` em sucesso; `0` se `pilha == NULL` ou se falhar a alocação do nó.
- **Memória:** a LSE interna aloca só o nó; a carga continua sendo de quem chamou.
- **Complexidade:** O(1).
- **Invariantes preservadas:** novo elemento fica no topo; invariantes da LSE mantidos.
- **Testes associados:** `missoes/M06/test_m06.c` (`lifo`, `independentes`, `propriedade`, `invalidos`), `tests/test_pilha.c`.

### `void *pilha_desempilhar(t_pilha *pilha)`
- **Pré-condições:** nenhuma (`pilha` pode ser `NULL`).
- **Pós-condições:** chama `lse_remover_inicio(pilha->lista)` e devolve a carga do topo sem liberá-la.
- **Retorno:** carga do topo; `NULL` se `pilha == NULL` ou vazia.
- **Memória:** libera apenas o nó interno; a carga volta para quem chamou.
- **Complexidade:** O(1).
- **Invariantes preservadas:** ordem LIFO mantida; topo passa para o elemento anterior (ou `NULL`).
- **Testes associados:** `missoes/M06/test_m06.c` (`lifo`, `independentes`, `propriedade`, `invalidos`), `tests/test_pilha.c`.

### `void *pilha_topo(const t_pilha *pilha)`
- **Pré-condições:** nenhuma (`pilha` pode ser `NULL`).
- **Pós-condições:** chama `lse_primeiro(pilha->lista)` sem alterar a pilha.
- **Retorno:** carga do topo; `NULL` se `pilha == NULL` ou vazia.
- **Memória:** não aloca nem libera memória.
- **Complexidade:** O(1).
- **Invariantes preservadas:** todas (só leitura, não remove).
- **Testes associados:** `missoes/M06/test_m06.c` (`lifo`, `independentes`, `invalidos`), `tests/test_pilha.c`.

### `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *))`
- **Pré-condições:** `pilha` é `NULL` ou veio de `pilha_criar`. Só passar `destruir_carga != NULL` se a pilha for a única dona das cargas.
- **Pós-condições:** chama `lse_destruir(pilha->lista, destruir_carga)` e libera `t_pilha`. Se `pilha == NULL`, não faz nada.
- **Retorno:** nenhum (`void`).
- **Memória:** libera os nós e a estrutura `t_pilha`; cargas só são liberadas se o callback não for `NULL` (no histórico futuro, usar `NULL`).
- **Complexidade:** O(n) (sem contar o custo do callback).
- **Invariantes preservadas:** nenhum nó nem a estrutura `t_pilha` ficam vazando.
- **Testes associados:** `missoes/M06/test_m06.c` (`lifo`, `independentes`, `propriedade`, `invalidos`), `tests/test_pilha.c`.

## M07 — Contratos implementados (`player`)
### `t_player *player_criar(void)`
- **Pré-condições:** nenhuma.
- **Pós-condições:** cria o controlador com `atual == NULL` e duas pilhas vazias (`historico` e `avanco`). Se alguma alocação falhar, libera o que já foi alocado antes de retornar `NULL`.
- **Retorno:** ponteiro para `t_player` em sucesso; `NULL` se faltar memória.
- **Memória:** alocada por `player_criar`; liberar com `player_destruir`.
- **Complexidade:** O(1).
- **Invariantes preservadas:** `historico != NULL`, `avanco != NULL`, ambos sem `NULL` internos.
- **Testes associados:** `missoes/M07/test_m07.c`, `tests/test_player.c`.

### `int player_reproduzir(t_player *p, t_musica *m)`
- **Pré-condições:** `p != NULL` e `m != NULL`.
- **Pós-condições:** se `p->atual == m`, retorna `1` sem mudar nada (preserva `avanco`). Se `p->atual == NULL`, define `p->atual = m` sem empilhar `NULL`. Se `p->atual != m`, empilha `p->atual` em `historico`, esvazia `avanco` e define `p->atual = m`. Se `pilha_empilhar` falhar, mantém o estado anterior intacto.
- **Retorno:** `1` em sucesso; `0` se `p == NULL`, `m == NULL` ou erro de memória.
- **Memória:** só aloca/libera nós das pilhas; não copia nem libera músicas.
- **Complexidade:** O(1) se mesma música ou `avanco` vazio; O(k) se precisar esvaziar `k` itens de `avanco`.
- **Invariantes preservadas:** nunca guarda `NULL` nas pilhas; estado intacto em erro.
- **Testes associados:** `missoes/M07/test_m07.c` (`navegacao`, `independentes`, `invalidos`), `tests/test_player.c`.

### `int player_anterior(t_player *p)`
- **Pré-condições:** `p != NULL`.
- **Pós-condições:** se `historico` estiver vazio, retorna `0` sem mudar nada. Caso contrário, empilha `p->atual` em `avanco` e move o topo de `historico` para `p->atual`. Se empilhar falhar, nada é removido de `historico`.
- **Retorno:** `1` em sucesso; `0` se `p == NULL`, histórico vazio ou falha de alocação.
- **Memória:** só manipula nós internos das pilhas; não libera músicas.
- **Complexidade:** O(1).
- **Invariantes preservadas:** nenhum `NULL` nas pilhas; estado preservado em falha.
- **Testes associados:** `missoes/M07/test_m07.c`, `tests/test_player.c`.

### `int player_avancar(t_player *p)`
- **Pré-condições:** `p != NULL`.
- **Pós-condições:** simétrica a `player_anterior`: se `avanco` estiver vazio, retorna `0`; senão empilha `p->atual` em `historico` e move o topo de `avanco` para `p->atual`, mantendo tudo intacto se empilhar falhar.
- **Retorno:** `1` em sucesso; `0` se `p == NULL`, avanço vazio ou falha de alocação.
- **Memória:** só manipula nós internos das pilhas; não libera músicas.
- **Complexidade:** O(1).
- **Invariantes preservadas:** nenhum `NULL` nas pilhas; estado preservado em falha.
- **Testes associados:** `missoes/M07/test_m07.c`, `tests/test_player.c`.

### `t_musica *player_atual(const t_player *p)`
- **Pré-condições:** nenhuma (`p` pode ser `NULL`).
- **Pós-condições:** não altera o player.
- **Retorno:** ponteiro da música atual, ou `NULL` se `p == NULL` ou sem música.
- **Memória:** só leitura.
- **Complexidade:** O(1).
- **Invariantes preservadas:** todas.
- **Testes associados:** `missoes/M07/test_m07.c`, `tests/test_player.c`.

### `void player_destruir(t_player *p)`
- **Pré-condições:** `p` é `NULL` ou veio de `player_criar`.
- **Pós-condições:** destrói `historico` e `avanco` com callback `NULL` e libera `p`. Se `p == NULL`, não faz nada.
- **Retorno:** nenhum (`void`).
- **Memória:** libera apenas as pilhas e `t_player`; **nunca** libera as músicas.
- **Complexidade:** O(h + k), onde `h` é o tamanho do histórico e `k` o tamanho do avanço.
- **Invariantes preservadas:** sem vazamento das pilhas/controlador e sem liberar músicas emprestadas.
- **Testes associados:** `missoes/M07/test_m07.c`, `tests/test_player.c`.

## M08 — Contratos implementados (`fila` + otimização da `lse`)
Os contratos públicos de `include/lse.h` permanecem inalterados; internamente `struct lse` ganhou `t_elem *fim` (invariantes: vazia ⇔ `inicio == NULL && fim == NULL && tamanho == 0`; um nó ⇔ `inicio == fim`; não vazia ⇒ `fim->prox == NULL`), reduzindo `lse_inserir_fim` de O(n) para O(1).

### `t_fila *fila_criar(void)`
- **Pré-condições:** nenhuma.
- **Pós-condições:** aloca `t_fila` e sua `t_lse` interna vazia (`lse_criar`). Em falha parcial (se `lse_criar` retornar `NULL`), libera `t_fila` antes de retornar `NULL`.
- **Retorno:** ponteiro para `t_fila` em sucesso; `NULL` se faltar memória.
- **Memória:** alocada por `fila_criar`; liberar com `fila_destruir`.
- **Complexidade:** O(1).
- **Invariantes preservadas:** `fila->lista != NULL` (LSE vazia válida).
- **Testes associados:** `missoes/M08/test_m08.c`, `tests/test_fila.c`.

### `int fila_enfileirar(t_fila *fila, void *carga)`
- **Pré-condições:** `fila != NULL`; usar `carga != NULL` na M08 (mantém a mesma política da LSE para `NULL`, sem validação extra).
- **Pós-condições:** delega para `lse_inserir_fim(fila->lista, carga)` sem copiar a carga. Em erro, mantém a fila intacta.
- **Retorno:** `1` em sucesso; `0` se `fila == NULL` ou falta de memória.
- **Memória:** a LSE interna aloca apenas o nó; a carga continua com quem chamou.
- **Complexidade:** O(n) antes da otimização; **O(1)** após `t_elem *fim` na LSE.
- **Invariantes preservadas:** ordem FIFO mantida; invariantes `inicio`, `fim` e `tamanho` preservados.
- **Testes associados:** `missoes/M08/test_m08.c` (`fifo`, `propriedade`), `tests/test_fila.c`.

### `void *fila_desenfileirar(t_fila *fila)`
- **Pré-condições:** nenhuma (`fila` pode ser `NULL`).
- **Pós-condições:** delega para `lse_remover_inicio(fila->lista)`, removendo a frente e devolvendo a carga sem liberá-la.
- **Retorno:** carga da frente; `NULL` se `fila == NULL` ou fila vazia.
- **Memória:** libera apenas o nó interno; a carga volta para quem chamou.
- **Complexidade:** O(1).
- **Invariantes preservadas:** ordem FIFO mantida; ao esvaziar, `inicio` e `fim` voltam a `NULL`.
- **Testes associados:** `missoes/M08/test_m08.c` (`fifo`, `propriedade`), `tests/test_fila.c`.

### `void *fila_frente(const t_fila *fila)`
- **Pré-condições:** nenhuma (`fila` pode ser `NULL`).
- **Pós-condições:** delega para `lse_primeiro(fila->lista)` sem remover nem alterar a fila.
- **Retorno:** carga da frente; `NULL` se `fila == NULL` ou vazia.
- **Memória:** só leitura.
- **Complexidade:** O(1).
- **Invariantes preservadas:** todas.
- **Testes associados:** `missoes/M08/test_m08.c` (`fifo`).

### `void fila_destruir(t_fila *fila, void (*destruir_carga)(void *))`
- **Pré-condições:** `fila` é `NULL` ou veio de `fila_criar`. Passar `destruir_carga != NULL` apenas se a fila tiver posse exclusiva das cargas restantes.
- **Pós-condições:** delega para `lse_destruir(fila->lista, destruir_carga)` e libera `t_fila`. Se `fila == NULL`, não faz nada.
- **Retorno:** nenhum (`void`).
- **Memória:** libera todos os nós internos e `t_fila`; cargas só são liberadas se `destruir_carga != NULL`.
- **Complexidade:** O(n) (sem contar o callback).
- **Invariantes preservadas:** sem vazamento de nós nem de `t_fila`.
- **Testes associados:** `missoes/M08/test_m08.c` (`fifo`, `propriedade`), `tests/test_fila.c`.

## M09 — Contratos implementados (`player` + `fila`)
Na M09, `player_criar` passa a criar também a `t_fila` interna (liberando `avanco`, `historico` e `p` se falhar) e `player_destruir` passa a destruir `fila` com callback `NULL` (custo O(h + a + q), nunca liberando músicas). Os contratos da M07 continuam iguais.

### `int player_enfileirar(t_player *p, t_musica *m)`
- **Pré-condições:** `p != NULL` e `m != NULL`.
- **Pós-condições:** coloca `m` no fim da fila interna via `fila_enfileirar`, permitindo duplicatas, sem alterar `atual`, `historico` ou `avanco`.
- **Retorno:** `1` em sucesso; `0` se `p == NULL`, `m == NULL` ou falta de memória.
- **Memória:** aloca só o nó interno da fila; não copia nem assume posse da música.
- **Complexidade:** O(1) (após M08).
- **Invariantes preservadas:** fila sem `NULL`; pilhas e `atual` intactos.
- **Testes associados:** `missoes/M09/test_m09.c`, `tests/test_miniplayer.c`.

### `t_musica *player_proxima(const t_player *p)`
- **Pré-condições:** nenhuma (`p` pode ser `NULL`).
- **Pós-condições:** consulta `fila_frente` sem remover nem alterar o estado.
- **Retorno:** música da frente da fila; `NULL` se fila vazia ou `p == NULL`.
- **Memória:** só leitura.
- **Complexidade:** O(1).
- **Invariantes preservadas:** todas.
- **Testes associados:** `missoes/M09/test_m09.c`, `tests/test_miniplayer.c`.

### `int player_proximo(t_player *p)`
- **Pré-condições:** `p != NULL`.
- **Pós-condições:** consulta `fila_frente`; se vazia, retorna `0` sem mudar nada. Senão chama `player_reproduzir(p, prox)` e, somente se retornar `1`, chama `fila_desenfileirar` para retirar uma entrada. Se `prox == p->atual`, consome uma entrada sem alterar pilhas; se diferente, limpa `avanco`. Em falha de reprodução, preserva fila e pilhas.
- **Retorno:** `1` em sucesso; `0` se `p == NULL`, fila vazia ou falha de memória.
- **Memória:** manipula apenas nós de fila/pilha; nunca libera músicas.
- **Complexidade:** O(k + 1), onde `k` é o tamanho do avanço limpo quando a música muda.
- **Invariantes preservadas:** nenhuma estrutura guarda `NULL`; estado intacto em erro.
- **Testes associados:** `missoes/M09/test_m09.c`, `tests/test_miniplayer.c`.

## M10 — Contratos implementados (`persistencia`)
### `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)`
- **Pré-condições:** `biblioteca != NULL`, `caminho != NULL` e não vazio; todas as cargas da biblioteca devem ser `t_musica *` válidas (sem `NULL`, `duracao >= 0`, `titulo` e `artista` com 1..79 bytes sem `;`, `\r` ou `\n`).
- **Pós-condições:** valida todos os registros antes de abrir `caminho` com `"w"` (não trunca arquivo existente se houver registro inválido); grava uma linha `id;titulo;artista;duracao\n` por música na ordem da lista, sem modificar a lista nem as músicas.
- **Retorno:** `1` se todas as escritas e `fclose` tiverem sucesso; `0` em qualquer erro.
- **Memória:** não aloca nem libera músicas ou nós; fecha o `FILE *` em todos os caminhos.
- **Complexidade:** tempo O(n), espaço auxiliar O(1).
- **Invariantes preservadas:** biblioteca original intacta; arquivo anterior preservado em erro de validação.
- **Testes associados:** `missoes/M10/test_m10.c`, `tests/test_persistencia.c`.

### `t_lse *biblioteca_carregar(const char *caminho)`
- **Pré-condições:** `caminho != NULL` e não vazio.
- **Pós-condições:** lê o arquivo com limite de 256 bytes por linha usando `fgetc` (detecta `NUL` embutido e linhas longas), aceita LF/CRLF/última linha sem quebra, rejeita linhas vazias, campos faltantes/extras, textos vazios ou `>= 80` bytes (sem truncar) e números inválidos/fora de `int` ou com espaços (via `strtol`), e reconstrói uma nova lista preservando ordem e duplicatas com `lse_inserir_fim`. Em qualquer erro, fecha o arquivo e destrói a lista parcial.
- **Retorno:** nova `t_lse *` proprietária das `t_musica` (vazia se arquivo tiver 0 bytes), ou `NULL` em qualquer erro (inclusive arquivo inexistente).
- **Memória:** aloca nova `t_lse` e todas as `t_musica`; quem chama deve liberar com `lse_destruir(lista, musica_destruir)`. Em erro, libera tudo sem vazamentos.
- **Complexidade:** tempo O(n), espaço auxiliar O(1) (mais O(n) da lista retornada).
- **Invariantes preservadas:** lista retornada válida e independente; nenhuma biblioteca anterior é alterada.
- **Testes associados:** `missoes/M10/test_m10.c`, `tests/test_persistencia.c`.

## M11 — Contratos da aplicação (`miniplayer`)
### `void miniplayer_exibir_apresentacao(void)`
- **Pré-condições:** nenhuma.
- **Pós-condições:** imprime o cabeçalho inicial da aplicação na saída padrão.
- **Retorno:** nenhum (`void`).
- **Memória:** não aloca nem libera memória.
- **Invariantes preservadas:** todas.
- **Testes associados:** execução manual/scriptada de `build/miniplayer`.

### `int miniplayer_executar(void)`
- **Pré-condições:** `stdin` e `stdout` disponíveis.
- **Pós-condições:** cria uma biblioteca (`t_lse`) e um `t_player` vazios, executa o menu textual tratando entradas inválidas, estruturas vazias e falhas de arquivo sem encerrar abruptamente, realiza troca segura ao carregar nova biblioteca (preservando a sessão atual em caso de erro) e, ao sair (`0` ou `EOF`), destrói o `player` antes de destruir a `biblioteca` com `musica_destruir`.
- **Retorno:** `0` ao encerrar normalmente; `1` se falhar a alocação inicial da biblioteca ou do player.
- **Memória:** aloca e libera `t_player`, `t_lse` e todas as `t_musica` da sessão; em falha ao inserir música cadastrada, libera a música imediatamente.
- **Invariantes preservadas:** nenhuma referência pendente (sem exclusão de músicas na aplicação e `player_destruir` sempre antes de `lse_destruir`); sessão preservada em falha de carga; busca por ID retorna a primeira ocorrência.
- **Testes associados:** duas execuções de `build/miniplayer`, `missoes/M11/test_m11.c`, `tests/test_miniplayer.c`.
