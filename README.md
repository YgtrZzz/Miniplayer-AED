# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Reprodução **simulada**.

**Dupla:** Ygor Gutierrz e André Silveira

## Compilação e Execução
`make` e `./build/miniplayer`.

A aplicação abre um menu textual com cadastro, listagem, localização por ID, reprodução simulada, navegação (`anterior` e `avançar`), fila de próximas (`enfileirar`, `próxima`, `próximo`) e persistência (`salvar` e `carregar` no formato M10).

## Testes
- **Testes das missões incrementais (recomendado):**
  - `make test_m02` — contrato da lista vazia (M02)
  - `make test_m03` — construção, inserção no início, percurso e destruição (M03)
  - `make test_m04` — inserção no fim, busca e remoção (M04)
  - `make test_m05` — inserção ordenada estável e testes de regressão (M05)
  - `make test_m06` — TAD Pilha por composição com LSE (M06)
  - `make test_m07` — histórico e navegação com duas pilhas (M07)
  - `make test_m08` — TAD Fila (FIFO) e otimização da LSE com ponteiro `fim` (M08)
  - `make test_m09` — integração da fila FIFO no controlador `player` (M09)
  - `make test_m10` — persistência textual da biblioteca em arquivo (M10)
  - `make test_m11` — integração completa de biblioteca, player e persistência (M11)
  - `make test_m11_san` — integração M11 com AddressSanitizer e UndefinedBehaviorSanitizer (em Linux/ambiente com `libasan` e `libubsan`)
  - `make test_missoes` — executa todas as missões instaladas em `missoes/M*/`
- **Testes unitários e demonstrações:**
  - `make build/test_musica && ./build/test_musica` (M01 — passando)
  - `make build/test_lse && ./build/test_lse` (M02–M04 — passando)
  - `make build/test_pilha && ./build/test_pilha` (M06, com teste próprio de intercalação — passando)
  - `make build/test_fila && ./build/test_fila` (M08 — passando)
  - `make build/test_player && ./build/test_player` (M07, teste próprio do `player` — passando)
  - `make build/test_miniplayer && ./build/test_miniplayer` (M09 + teste próprio de casos limite da M11 — passando)
  - `make build/test_persistencia && ./build/test_persistencia` (M10, teste próprio; também aceita `salvar <arq>` e `carregar <arq>` em duas execuções)
  - `make test` — executa todos os testes acima (`test_musica`, `test_lse`, `test_pilha`, `test_fila`, `test_player`, `test_miniplayer`, `test_persistencia` — todos passando).

## Contratos
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`.
- Biblioteca possui as músicas; histórico e fila só as referenciam.
- Antes de liberar uma música, remover referências a ela de fila e histórico.

## Como documentar
Preencher `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md` a cada missão. Ver `GUIA_ESTUDANTE.md`.

## Estado atual (M01 a M11)
- **M01:** módulo `musica` (`musica_criar`, `musica_destruir`) e testes em `tests/test_musica.c`.
- **M02:** TAD `lse` opaco, criação, tamanho, consulta ao primeiro elemento e destruição de lista vazia (`make test_m02`).
- **M03:** encadeamento de nós, `lse_inserir_inicio`, `lse_percorrer` com callback e `lse_destruir` com callback opcional (`make test_m03`).
- **M04:** `lse_inserir_fim`, `lse_buscar`, `lse_remover` e `lse_remover_inicio` (`make test_m04`).
- **M05:** `lse_inserir_ordenado` com comparador genérico e estabilidade em empates (`make test_m05`).
- **M06:** TAD `pilha` genérico LIFO por composição sobre a LSE (`make test_m06` e `tests/test_pilha.c`).
- **M07:** módulo `player` (`include/player.h` e `src/player.c`) com histórico e avanço usando duas pilhas (`make test_m07` e `tests/test_player.c`).
- **M08:** TAD `fila` genérico FIFO por composição sobre a LSE e otimização de `lse_inserir_fim` para O(1) com ponteiro `fim` privado (`make test_m08` e `tests/test_fila.c`).
- **M09:** integração da `fila` ao `player` (`player_enfileirar`, `player_proxima`, `player_proximo`) e demonstração com biblioteca (`make test_m09` e `tests/test_miniplayer.c`).
- **M10:** módulo `persistencia` (`include/persistencia.h` e `src/persistencia.c`) para salvar e carregar a biblioteca em texto (`make test_m10` e `tests/test_persistencia.c`).
- **M11:** integração final da aplicação executável `build/miniplayer` com menu textual (`include/miniplayer.h`, `src/miniplayer.c`, `src/main.c`), atualização do alvo principal do `Makefile`, regressão completa e teste próprio de casos limite (`make test_m11` e `tests/test_miniplayer.c`).
- **Pendentes:** apresentação final (M12) e execução de `make test_m11_san` em ambiente Linux com `libasan`/`libubsan`.
