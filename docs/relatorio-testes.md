# Relatório de testes

## M01 — Resultados (`musica`)
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | `musica_criar` | dados válidos (`1, "Teste", "Artista", 180`) | ponteiro não nulo e campos corretos | igual | ok |
| T02 | M01 | `musica_criar` | alteração da string original após criação | `m->titulo` permanece `"Original"` (cópia independente) | igual | ok |
| T03 | M01 | `musica_criar` | strings com 199 caracteres (`> 79`) | truncamento em 79 caracteres com `'\0'` final | igual | ok |
| T04 | M01 | `musica_criar` | `titulo == NULL`, `artista == NULL` ou `duracao < 0` | retorno `NULL` | igual | ok |
| T05 | M01 | `musica_destruir` | ponteiro `NULL` | sem erro / sem acesso inválido | igual | ok |

## Casos-limite
- **Estrutura vazia:** testada em M02 a M10 (LSE vazia com tamanho 0 e `inicio == fim == NULL`; pilha e fila vazias retornando `NULL`; `player` recém-criado com `atual == NULL` e `anterior`/`avancar`/`proximo` retornando `0`; arquivo de 0 bytes na M10 gerando lista vazia válida).
- **Estrutura com um elemento:** testada em M03 a M10 (inserção e remoção do único nó zerando `inicio` e `fim`; pilha e fila voltando a ficar vazias; `player` com 1 música sem histórico nem avanço; ida e volta de 1 música com 79 bytes na M10).
- **Chave inexistente:** testada em M04 (`lse_buscar` e `lse_remover` retornam `NULL` sem alterar a lista) e M10 (arquivo inexistente retorna `NULL`).
- **Falha de alocação e erro de arquivo:** todo `malloc`, `pilha_empilhar`, `player_reproduzir` e `lse_inserir_fim` é checado antes de alterar o estado, liberando alocações parciais em `pilha_criar`, `fila_criar`, `player_criar` e `biblioteca_carregar` (que também fecha `FILE *` e destrói a lista parcial com `musica_destruir`). Em `player_proximo`, consultamos `fila_frente` antes de retirar. A falha de alocação não foi forçada na prática; para simular em teste, basta trocar temporariamente `malloc` por uma função de teste que devolva `NULL`.

## Memória
- **Ambiente e compilação:** Windows com GCC (MSYS2 UCRT64), compilando tudo com `-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` sem nenhum aviso.
- **Revisão manual de `malloc` e `free`:**
  - `musica`: `musica_criar` aloca 1 `t_musica`; `musica_destruir` dá `free`.
  - `lse`: `lse_criar` aloca `t_lse` (`inicio`, `fim`, `tamanho`); inserções alocam 1 `t_elem`; remoções liberam só o nó e devolvem a carga; `lse_destruir` libera todos os nós (chamando callback se não for `NULL`) e a `t_lse`.
  - `pilha` e `fila`: alocam a struct + `t_lse` (liberando a struct se `lse_criar` falhar); destruir chama `lse_destruir` e dá `free` na struct.
  - `player`: aloca `t_player` + 2 `t_pilha` + 1 `t_fila` (desfazendo alocações parciais em erro); `player_destruir` destrói as duas pilhas e a fila com callback `NULL` e libera `t_player`, sem liberar músicas.
  - `persistencia`: `biblioteca_salvar` não aloca músicas e fecha o `FILE *`; `biblioteca_carregar` aloca nova `t_lse` e `t_musica`, liberando a música pendente, fechando `FILE *` e chamando `lse_destruir(lista, musica_destruir)` em qualquer erro.
  - `miniplayer`: cria `biblioteca` e `player` na inicialização; em falha ao inserir música cadastrada chama `musica_destruir`; ao carregar novo arquivo só destrói `player` e `biblioteca` antigos depois que `nova_bib` e `novo_player` foram criados; ao sair (`0` ou `EOF`), chama `player_destruir` antes de `lse_destruir(biblioteca, musica_destruir)`.
- **Observação:** no ambiente local (Windows com MSYS2 UCRT64 GCC 16.1.0), não há Valgrind nativo e a tentativa de compilar com `-fsanitize=address,undefined` (`make test_m11_san`) falhou na ligação (`cannot find -lasan` / `cannot find -lubsan`), pois o MinGW-w64 não inclui essas bibliotecas. Por isso, revisamos manualmente todos os `malloc`/`free`, mantivemos todos os avisos ligados e deixamos o alvo `test_m11_san` pronto para execução em Linux.

## M02 — Resultados (`lse` — contrato de lista vazia)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T06 | M02 | `lse_criar` (antes da implementação) | stub retornando `NULL` | falha na asserção `l != NULL` | falha esperada confirmada | ok |
| T07 | M02 | `lse_criar`/`tamanho`/`primeiro`/`destruir` | lista recém-criada vazia | `l != NULL`, tamanho 0, primeiro `NULL`, destruição limpa | `M02: teste de contrato passou.` | ok |

## M03 — Resultados (`lse` — construção e percurso)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T10 | M03 | `criar`/`tamanho`/`primeiro`/`percorrer` | lista vazia | 0, `NULL`, 0 visitas | igual | ok |
| T11 | M03 | `inserir_inicio`/`percorrer` | 1 elemento | tamanho 1, 1 visita | igual | ok |
| T12 | M03 | `inserir_inicio`/`percorrer` | 3 elementos | ordem 3, 2, 1 (LIFO na cabeça) | igual | ok |
| T13 | M03 | carga genérica | `t_musica` (na stack) e carga `NULL` | tamanho 2, primeiro `NULL`, 2 visitas | igual | ok |
| T14 | M03 | `destruir` com callback | 4 inteiros alocados no heap | callback chamado 4 vezes e memória liberada | igual | ok |
| T15 | M03 | robustez | `inserir_inicio(NULL, ...)`, `percorrer` com `NULL` | retorno 0 / sem efeito | igual | ok |

## M04 — Resultados (`lse` — inserção no fim, busca e remoção)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T20 | M04 | `lse_inserir_fim` | lista vazia, depois mais 2 elementos | ordem a, b, c; tamanho 3 | igual | ok |
| T21 | M04 | `lse_buscar` | primeiro, meio, último | ponteiro da própria carga | igual | ok |
| T22 | M04 | `lse_buscar` | chave ausente | `NULL`, lista inalterada | igual | ok |
| T23 | M04 | `lse_remover` | meio, fim, início | carga devolvida; ordem e tamanho corretos | igual | ok |
| T24 | M04 | `lse_remover` | único elemento | lista vazia (`tamanho == 0`, `primeiro == NULL`) | igual | ok |
| T25 | M04 | `lse_remover` + reinserir | esvaziar e inserir fim/início | encadeamento íntegro | igual | ok |
| T26 | M04 | `lse_remover` | chave duplicada `(5, 5, 8)` | apenas a 1ª ocorrência é removida | igual | ok |
| T27 | M04 | `lse_remover`/`lse_remover_inicio` | chave inexistente; lista vazia | `NULL`; lista inalterada | igual | ok |
| T28 | M04 | `lse_remover_inicio` | lista com 3 elementos até esvaziar | `a`, `b`, `c` e depois `NULL` | igual | ok |
| T29 | M04 | genérico | registro `t_musica`, comparador por `id` | busca e remoção por `id` | igual | ok |
| T30 | M04 | robustez | lista `NULL`, callback `NULL` em `buscar` e `remover` | `0` / `NULL`, sem acesso indevido | igual | ok |
| T31 | M02/M03/Kit | regressão | `test_musica`, `test_lse`, `test_m02`, `test_m03` | todos passam sem alteração de asserções | igual | ok |

Comandos executados (a partir da raiz `miniplayer/`): compilação individual com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` (equivalente aos alvos `make test_musica`, `make build/test_lse`, `make test_m02`, `make test_m03`, `make test_m04` e `make test_missoes`).

## M05 — Resultados (`lse` — inserção ordenada)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T32 | M05 | `test_m05` (antes da implementação) | stubs `assert(1==0)` | falha esperada na linha 20 | `Assertion failed: 1==0` | ok |
| T33 | M05 | `lse_inserir_ordenado` | lista vazia, início, fim e meio (`20, 10, 30, 25`) | ordem `[10, 20, 25, 30]`, tamanho 4 | igual | ok |
| T34 | M05 | `lse_inserir_ordenado` | empates com `musica_t` (`a(10), b(10), c(5), d(10)`) | ordem estável `&c, &a, &b, &d` | igual | ok |
| T35 | M05 | `lse_inserir_ordenado` | `lista == NULL` e `comparar == NULL` | retorno `0`, lista inalterada | igual | ok |
| T36 | M05 | `lse_inserir_ordenado` + remoção | remover do meio, esvaziar e reinserir ordenado | ordem e tamanho preservados | igual | ok |
| T37 | M01–M04 | regressão | `test_musica`, `test_lse`, `test_m02`, `test_m03`, `test_m04` | todos passam sem avisos | igual | ok |

Comandos executados (Windows/MSYS2): `mingw32-make -n test_missoes` (confirmando descoberta automática de `test_m02`, `test_m03`, `test_m04` e `test_m05`) e compilação/execução com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` de todos os binários sem avisos.

## M06 — Resultados (`pilha` — composição sobre `lse`)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T38 | M06 | `test_m06` (antes da implementação) | stubs de `src/pilha.c` | falha na asserção `p != NULL` (linha 8) | `Assertion failed: p` | ok |
| T39 | M06 | `lifo` (`test_m06.c`) | vazia, empilhar a/b, topo 2x, desempilhar b, empilhar c, desempilhar c/a/vazia, reempilhar | ordem LIFO e topo não destrutivo | igual | ok |
| T40 | M06 | `independentes` (`test_m06.c`) | duas pilhas `p` e `q` com structs distintos | operações em `p` não afetam `q` | igual | ok |
| T41 | M06 | `propriedade` (`test_m06.c`) | 3 cargas no heap; desempilhar 1 (sem liberar) e destruir restantes com callback; destruir vazia com callback | carga desempilhada íntegra; callback chamado 2 vezes (e 0 na vazia) | igual | ok |
| T42 | M06 | `invalidos` (`test_m06.c`) | `pilha == NULL` em empilhar, topo, desempilhar e destruir | `0` / `NULL` / sem efeito | igual | ok |
| T43 | M06 | `teste_intercalacao` (`tests/test_pilha.c`) | empilhar A, B, C; topo 2x; desempilhar C; empilhar D; desempilhar D, B, A; esvaziar e reusar | ordem `C`, depois `D, B, A`, depois `NULL` e reuso limpo | `test_pilha: OK` | ok |
| T44 | M01–M05 | regressão | `test_musica`, `test_lse`, `test_m02`, `test_m03`, `test_m04`, `test_m05` | todos passam sem avisos | igual | ok |

Comandos executados (Windows/MSYS2): `mingw32-make -n test_missoes` (confirmando descoberta automática de `test_m02` a `test_m06`) e compilação/execução com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` de todos os testes (`test_m06`, `test_pilha` e regressão M01–M05) sem avisos.

## M07 — Resultados (`player` — histórico e navegação)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T45 | M07 | `make -n test_m07` (antes de criar `player.c`) | módulo ainda não criado | erro de alvo ausente (`src/player.c`) | confirmado | ok |
| T46 | M07 | `navegacao` (`test_m07.c`) | vazio, reproduzir A/B/C, voltar até A, avançar até C, repetir B (preserva avanço), ramificar com D (limpa avanço) | transições corretas e músicas preservadas | igual | ok |
| T47 | M07 | `independentes` (`test_m07.c`) | dois players `p` e `q`, repetição de A em `p`, destruir `p` sem afetar `q` | instâncias isoladas | igual | ok |
| T48 | M07 | `invalidos` (`test_m07.c`) | `p == NULL`, `m == NULL` (vazio e com atual), destruir `NULL` e player vazio | `0` / `NULL` / sem erro e estado intacto | igual | ok |
| T49 | M07 | `tests/test_player.c` (teste próprio) | tabela do enunciado, repetição `m1 -> m2 -> m1 -> m3` com músicas no heap e `player_destruir` | ordem correta, `avanco` preservado na repetição e músicas no heap intactas | `test_player: OK` | ok |
| T50 | M01–M06 | regressão | `test_musica`, `test_lse`, `test_pilha`, `test_m02` a `test_m06` | todos passam sem avisos | igual | ok |

Comandos executados (Windows/MSYS2): `mingw32-make -n test_missoes` (confirmando descoberta automática de `test_m02` a `test_m07`) e compilação/execução com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` de `test_m07`, `test_player` e toda a regressão M01–M06 sem avisos.

## M08 — Resultados (`fila` e otimização da `lse`)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T51 | M08 | `test_m08` (antes da implementação) | stubs de `src/fila.c` | falha na asserção `f&&g` (linha 21) | `Assertion failed: f&&g` | ok |
| T52 | M08 | `test_m08` e `test_fila` (Etapa A, antes da otimização) | fila pronta sobre LSE ainda O(n) | `M08: testes aprovados` e `test_fila: OK` | igual | ok |
| T53 | M08 | `fifo` (`test_m08.c`, após otimização) | duas filas independentes, vazia, frente 2x, enfileirar/desenfileirar FIFO, esvaziar/reusar e entradas `NULL` | ordem FIFO correta, frente não destrutiva e `NULL` seguro | igual | ok |
| T54 | M08 | `propriedade` (`test_m08.c`, após otimização) | 2 cargas no heap; desenfileirar 1 sem liberar e destruir restante com callback | carga desenfileirada liberada pelo chamador; callback chamado 1 vez | igual | ok |
| T55 | M08 | `lista_mista` (`test_m08.c`, após otimização) | operações mistas (`inserir_inicio`, `inserir_fim`, `remover` do último/único, `inserir_ordenado` no fim com empate, `remover_inicio` até zerar e reinserir) | `inicio`, `fim` e `tamanho` íntegros em todas as transições | `M08: testes aprovados` | ok |
| T56 | M08 | `tests/test_fila.c` (kit inicial) | criação, FIFO e destruição | `test_fila: OK` | igual | ok |
| T57 | M01–M07 | regressão | `test_musica`, `test_lse`, `test_pilha`, `test_player`, `test_m02` a `test_m07` | todos passam sem avisos após alteração de `src/lse.c` | igual | ok |

Comandos executados (Windows/MSYS2): `mingw32-make -n test_missoes` (confirmando descoberta automática de `test_m02` a `test_m08`) e compilação/execução com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` de `test_m08`, `test_fila` e toda a regressão M01–M07 sem avisos.

## M09 — Resultados (`player` + `fila`)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T58 | M09 | compilação inicial | `test_m09.c` antes das novas declarações | erro de declaração implícita | confirmado | ok |
| T59 | M09 | `integracao` (`test_m09.c`) | fila vazia, enfileirar B/C, `proximo`, `anterior`/`avancar` sem consumir fila, `proximo` limpando avanço | todas as transições corretas e músicas intactas | igual | ok |
| T60 | M09 | `limites` (`test_m09.c`) | `NULL`, duplicatas `(A, A)`, primeira reprodução pela fila, repetir atual consumindo fila, duas instâncias independentes | retorno `0`/`NULL` seguro, duplicatas e isolamento corretos | `M09: testes aprovados.` | ok |
| T61 | M09 | `tests/test_miniplayer.c` (demo) | biblioteca (`t_lse`) dona das músicas + `player` com pilhas e fila rodando a simulação completa | reprodução simulada correta e destruição segura (`player` antes da biblioteca) | `test_miniplayer: OK` | ok |
| T62 | M01–M08 | regressão | `test_musica`, `test_lse`, `test_pilha`, `test_fila`, `test_player`, `test_m02` a `test_m08` | todos passam sem avisos | igual | ok |

Comandos executados (Windows/MSYS2): `mingw32-make -n test_missoes` (incluindo `test_m07` com `src/fila.c` e `test_m09`) e compilação/execução com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` de todos os testes sem avisos.

## M10 — Resultados (`persistencia` — biblioteca em arquivo texto)
| ID | Missão | Função/contrato | Cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|---|
| T63 | M10 | `make -n test_m10` (antes de criar `persistencia.c`) | módulo ainda não criado | erro de alvo ausente (`src/persistencia.c`) | confirmado | ok |
| T64 | M10 | `test_m10.c` (ida e volta) | lista vazia, 3 músicas com duplicatas, CRLF e última linha sem quebra | ordem e campos preservados; arquivo vazio gera lista vazia | igual | ok |
| T65 | M10 | `test_m10.c` (inválidos) | duração negativa, campos vazios/extras/faltantes, overflow, linha vazia, linha > 256 bytes, `NUL` embutido, arquivo inexistente | `NULL` sem vazar memória | igual | ok |
| T66 | M10 | `test_m10.c` (validação prévia) | salvar música com `;` no título sobre arquivo `"preservar\n"` e argumentos `NULL` | retorna `0` e preserva arquivo existente intacto | `M10: testes passaram` | ok |
| T67 | M10 | `tests/test_persistencia.c` (teste próprio) | caminho `""`, `id` negativo, `duracao == 0`, texto 79 vs. 80 bytes, espaços em números, carga `NULL` e troca segura de biblioteca com `player` | bordas validadas e sessão anterior preservada em falha | `test_persistencia: OK` | ok |
| T68 | M10 | demonstração em 2 execuções | execução 1 (`salvar`), encerra processo, execução 2 (`carregar` + reproduzir no `player`) | 2 músicas salvas e recuperadas com sucesso em processos separados | confirmado | ok |
| T69 | M01–M09 | regressão | `test_musica`, `test_lse`, `test_pilha`, `test_fila`, `test_player`, `test_miniplayer`, `test_m02` a `test_m09` | todos passam sem avisos | igual | ok |

Comandos executados (Windows/MSYS2): `mingw32-make -n test_missoes` (confirmando `test_m02` a `test_m10`), compilação e execução com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` de `test_m10`, `test_persistencia` (incluindo as duas execuções `salvar` e `carregar`) e regressão completa sem avisos.

## M11 — Evidências finais
Dupla: Ygor Gutierrz e André Silveira | Commit: `main` (M11) | Ambiente: Windows 11, MSYS2 UCRT64 GCC 16.1.0, `mingw32-make`

| Caso/comando | Esperado | Obtido | Status | Evidência |
|---|---|---|---|---|
| `make test` | aprovação | 7 testes aprovados (`test_musica`, `test_lse`, `test_pilha`, `test_fila`, `test_player`, `test_miniplayer`, `test_persistencia`) | ok | compilados com `-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude` sem avisos; todos imprimiram `OK` |
| `make test_missoes` | aprovação | 10 testes incrementais (`test_m02` a `test_m11`) aprovados | ok | `mingw32-make -n test_missoes` e execução de `test_m02`..`test_m11` sem avisos |
| `make test_m11` | aprovação | `M11: integracao aprovada` | ok | fluxo A/B/C, salvar, destruir, recarregar, conferir ordem e destruir `player` antes da biblioteca |
| `make test_m11_san` | sem diagnósticos | erro de ligação no Windows MSYS2 (`cannot find -lasan` e `cannot find -lubsan`) | pendente (Linux) | compilação tentada com `-fsanitize=address,undefined` e `-fsanitize=undefined`; sem `libasan`/`libubsan`, Clang ou WSL na máquina local |
| duas execuções | biblioteca recuperada | Execução 1 salvou A, B e C em arquivo M10 e encerrou (`exit=0`); Execução 2 carregou as 3 músicas na mesma ordem com sessão nova vazia (`exit=0`) | ok | `build/miniplayer` executado em dois processos separados cobrindo o fluxo A/B/C completo pelo menu |
| arquivo inválido | sessão preservada | ao carregar arquivo com duração negativa (`-1`), exibiu erro e manteve biblioteca (3 músicas), atual (`A`) e próxima (`B`) intactas | ok | verificado no menu da Execução 2 e no teste automatizado `tests/test_miniplayer.c` |
| teste próprio | arquivo inválido preserva sessão ativa (`atual`, histórico, avanço e fila) e recarga com IDs duplicados preserva ordem e encontra 1ª ocorrência | aprovado (`test_miniplayer: OK`) | ok | função `teste_m11_casos_limite` em `tests/test_miniplayer.c` (sem avisos) |

### Defeitos e correções
- Atualizamos o alvo `$(APP)` no `Makefile` para ligar todos os módulos da aplicação (`main.c`, `miniplayer.c`, `player.c`, `pilha.c`, `fila.c`, `lse.c`, `musica.c`, `persistencia.c`) e `test_miniplayer` para incluir `src/persistencia.c`.
- Ao automatizar a execução em dois processos no PowerShell, o pipe inseriu BOM UTF-8 na primeira linha da entrada; corrigimos o comando de teste usando redirecionamento de arquivo (`< entrada.txt`), confirmando o funcionamento normal de todas as opções do menu.
- Não encontramos falhas nos TADs das M01–M10 durante a integração.

### Limitações e pendências
- **Sanitizadores no ambiente local:** `make test_m11_san` não pôde ser executado no Windows MSYS2 UCRT64 por ausência de `libasan` e `libubsan` (nem há WSL/Valgrind instalados). O alvo `missoes/M11/Makefile.incremental` está intacto e pendente de execução em Linux no laboratório antes da apresentação M12.
- **Exclusão de músicas:** não implementada no menu (opcional na M11), evitando referências pendentes no `player`.
- **IDs duplicados:** listagem e busca exibem todas as ocorrências com sua posição na lista, mas reproduzir/enfileirar por ID usam a primeira ocorrência retornada por `lse_buscar`.
- **Callback de `biblioteca_salvar`:** usa contexto `static` privado por causa da assinatura fixa de `lse_percorrer`, sendo uma solução sequencial (não reentrante).

### Roteiro de demonstração M12
1. **Compilação e testes (2 min):** rodar `make`, `make test`, `make test_missoes` e `make test_m11_san` (no Linux do laboratório), mostrando compilação limpa sem avisos.
2. **Execução 1 no menu (`./build/miniplayer`, 3 min):** cadastrar A, B e C, listar, localizar por ID, executar o fluxo obrigatório (`reproduzir A` → `enfileirar B, C` → `próximo` → `anterior` → conferir próxima `C` → `avançar` → `anterior` → `próximo` → `avançar` falha e fila vazia), testar uma opção inválida, salvar a biblioteca e sair (`0`).
3. **Execução 2 e recuperação (2 min):** abrir `./build/miniplayer` novamente, carregar o arquivo salvo, conferir que ordem/campos voltaram iguais com sessão vazia, reproduzir A, enfileirar B, tentar carregar um arquivo inválido e mostrar que biblioteca, atual e fila permanecem intactas.
4. **Decisões técnicas — fala da dupla (3 min):**
   - **Ygor Gutierrz:** explicar a propriedade de memória e encapsulamento (biblioteca dona das músicas, `player` emprestando referências, destruição de `player` antes da biblioteca, troca segura ao carregar e composição de `pilha`/`fila` sobre `lse` sem expor `t_elem`).
   - **André Silveira:** explicar a otimização O(1) de `lse_inserir_fim` com ponteiro `fim` privado (M08), o comportamento de `proximo` vs. `avancar` (M09) e o formato textual/validação da persistência sem salvar ponteiros (M10).
