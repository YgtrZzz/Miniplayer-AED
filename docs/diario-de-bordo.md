# Diário de bordo

## Missão M01 — 11/11
- **Integrantes e papéis:** Codificador: Ygor Gutierrz | Revisor: André Silveira
- **Objetivo:** praticar alocação dinâmica em C e implementar `musica_criar` e `musica_destruir` com cópia segura de strings.
- **O que implementamos:** `musica_criar` (alocação no heap, checagem de `titulo`/`artista` nulos e `duracao >= 0`, cópia com `copiar_texto`) e `musica_destruir` em `src/musica.c`; mais casos de teste em `tests/test_musica.c`.
- **Decisão técnica e justificativa:** usamos `strncpy` e colocamos `'\0'` na última posição para não passar do tamanho do vetor e não aceitar duração negativa. `musica_destruir` recebe `void *` para servir de callback na LSE depois.
- **Problema encontrado e solução:** o teste do kit só testava um caso simples; adicionamos testes de cópia independente, string grande, dados inválidos e `musica_destruir(NULL)`.
- **Evidências de testes:** `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_musica.c src/musica.c` compilou sem avisos e imprimiu `test_musica: OK`.
- **Próxima ação:** M02 — contratos iniciais do TAD LSE (lista vazia).

## Missão M02 — 13/11
- **Integrantes e papéis:** Codificador: André Silveira | Revisor: Ygor Gutierrz
- **Objetivo:** manter `t_lse` opaco e `t_elem` interno e implementar criação, consultas e destruição de lista vazia.
- **O que implementamos:** `lse_criar`, `lse_tamanho`, `lse_primeiro` e a base de `lse_destruir` em `src/lse.c`; pasta `missoes/M02/` instalada.
- **Decisão técnica e justificativa:** definimos `lse_tamanho(NULL) == 0` e `lse_primeiro(NULL) == NULL` para evitar acessar ponteiro `NULL`, mantendo `t_elem` escondido em `src/lse.c`.
- **Problema encontrado e solução:** antes da implementação, `TESTE_INCREMENTAL_M02.c` falhou em `l != NULL` porque `lse_criar` ainda era stub. Depois de implementar as 4 funções em `src/lse.c`, passou sem mexer no teste.
- **Evidências de testes:** compilação sem avisos com `-std=c11 -Wall -Wextra -Wpedantic`; execução imprimiu `M02: teste de contrato passou.`.
- **Próxima ação:** M03 — inserção no início, percurso por callback e destruição com nós.

## Missão M03 — 16/11
- **Integrantes e papéis:** Codificador: Ygor Gutierrz | Revisor: André Silveira
- **Objetivo:** encadear nós na LSE, inserir no início, percorrer usando callback sem expor `t_elem` e destruir nós com callback opcional.
- **O que implementamos:** `t_lse_visitar` e `lse_percorrer` em `include/lse.h`; `lse_inserir_inicio`, `lse_percorrer` e `lse_destruir` completa em `src/lse.c`; testes em `missoes/M03/test_m03.c`.
- **Decisão técnica e justificativa:** aceitamos carga `NULL` em `lse_inserir_inicio` porque o nó ainda existe; inserção no início é O(1). No `test_m03.c`, usamos uma `t_musica` local para não precisar linkar `src/musica.c` nem mexer no `Makefile.incremental` da M03.
- **Problema encontrado e solução:** o enunciado usou `t_visitar` na assinatura de `lse_percorrer`, mas o `typedef` era `t_lse_visitar`; usamos `t_lse_visitar` em `include/lse.h`.
- **Evidências de testes:** compilou sem avisos com o `Makefile.incremental` original da M03 e imprimiu `M03: todos os testes passaram.`. Regressão da M02 aprovada.
- **Próxima ação:** M04 — `lse_inserir_fim`, `lse_buscar`, `lse_remover` e `lse_remover_inicio`.

## Missão M04 — 18/11
- **Integrantes e papéis:** Codificador: André Silveira | Revisor: Ygor Gutierrz
- **Objetivo:** implementar inserção no fim, busca por chave com callback e remoção (no início e por chave) mantendo a lista consistente.
- **O que implementamos:** `lse_inserir_fim`, `lse_buscar`, `lse_remover` e `lse_remover_inicio` em `src/lse.c` (deixando `lse_inserir_ordenado` como stub da M05); testes em `missoes/M04/test_m04.c`; bloco de `test_missoes` no `Makefile` principal.
- **Decisão técnica e justificativa:** `lse_inserir_fim` percorre a lista em O(n) (sem ponteiro `fim`, que fica para a M08). Em `lse_remover`, usamos `anterior` e `atual` para tratar cabeça e meio/fim, liberando só o nó e devolvendo a carga. Evitamos cargas `NULL` nos testes de busca/remoção pela ambiguidade do retorno `NULL`.
- **Problema encontrado e solução:** (1) o `test_m04.c` do kit definia `musica_t` no topo mas usava `t_musica` em `teste_generico_musicas` e não compilava; incluímos `"musica.h"` e ajustamos o comparador sem mexer nas asserções. (2) o enunciado escreveu `t_comparador_lse`, mas `lse.h` já usava `t_comparador`; mantivemos `t_comparador`.
- **Evidências de testes:** GCC (`-std=c11 -Wall -Wextra -Wpedantic`) sem avisos; passaram `test_musica`, `test_lse`, `test_m02`, `test_m03` e `test_m04`. `test_pilha` e `test_fila` ainda falham por serem stubs de M06/M08.
- **Próxima ação:** M05 — `lse_inserir_ordenado` e testes.

## Missão M05 — 23/11
- **Integrantes e papéis:** Codificador: Ygor Gutierrz | Revisor: André Silveira
- **Objetivo:** implementar `lse_inserir_ordenado` com comparador genérico para lista vazia, início, meio, fim e empates estáveis, além de testar regressão.
- **O que implementamos:** `lse_inserir_ordenado` em `src/lse.c`, comentário da função em `include/lse.h` e os 3 testes em `missoes/M05/test_m05.c` (no lugar dos `assert(1==0)`), instalando `missoes/M05/` sem mexer no `Makefile`.
- **Decisão técnica e justificativa:** usamos `anterior` e `atual` avançando enquanto `atual != NULL && comparar(atual->carga, carga) <= 0`. O `<=` mantém empates na ordem de chegada (estável), com tempo O(n) no pior caso e espaço extra O(1), sem expor `t_elem` nem copiar cargas.
- **Problema encontrado e solução:** (1) antes de implementar, `test_m05.c` falhou na linha 20 (`assert(1==0)`) como esperado; depois de preencher os 3 testes usando `lse_percorrer`, passou tudo sem avisos. (2) o texto de objetivos citou `t_lse_comparador`, mas o contrato e `lse.h` usam `t_comparador`; mantivemos `t_comparador`.
- **Evidências de testes:** `mingw32-make -n test_missoes` achou `test_m05` sozinho; GCC sem avisos; passaram `test_m05` (`M05: todos os testes passaram.`) e a regressão (`test_musica`, `test_lse`, `test_m02` a `test_m04`).
- **Próxima ação:** M06 — implementar o TAD Pilha (`src/pilha.c`) usando a LSE.

## Missão M06 — 25/11
- **Integrantes e papéis:** Codificador: André Silveira | Revisor: Ygor Gutierrz
- **Objetivo:** implementar o TAD Pilha (LIFO) em `src/pilha.c` reutilizando a LSE das M03–M05, sem expor `t_elem` e sem integrar o histórico ainda.
- **O que implementamos:** `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir` em `src/pilha.c` chamando `lse_*`; comentários das funções em `include/pilha.h`; teste próprio de intercalação em `tests/test_pilha.c`; pasta `missoes/M06/` instalada sem mexer no `Makefile`.
- **Decisão técnica e justificativa:** mantivemos `struct pilha { t_lse *lista; };` privada e usamos o início da LSE como topo para ter O(1) em empilhar, desempilhar e consultar topo. Em `pilha_criar`, liberamos `pilha` caso `lse_criar()` falhe. O teste de intercalação ficou em `tests/test_pilha.c` para manter `missoes/M06/test_m06.c` igual ao do kit.
- **Problema encontrado e solução:** antes da implementação, `test_m06.c` falhou na linha 8 (`Assertion failed: p`) porque os stubs retornavam `NULL`. Depois de incluir `<stdlib.h>` e delegar para `lse_*`, passou tudo sem avisos.
- **Evidências de testes:** `mingw32-make -n test_missoes` achou `test_m06` sozinho; GCC (`-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`) compilou sem avisos; passaram `test_m06`, `test_pilha` (com `teste_intercalacao`) e toda a regressão (`test_musica`, `test_lse`, `test_m02` a `test_m05`). Só `test_fila` segue falhando até a M08.
- **Próxima ação:** M07 — integrar a pilha no histórico de reprodução.

## Missão M07 — 27/11
- **Integrantes e papéis:** Codificador: Ygor Gutierrz | Revisor: André Silveira
- **Objetivo:** criar o módulo `player` (`include/player.h` e `src/player.c`) para controlar histórico e avanço usando duas instâncias independentes de `t_pilha`, sem liberar músicas nem acessar a LSE diretamente.
- **O que implementamos:** `player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual` e `player_destruir` em `src/player.c`; interface opaca em `include/player.h`; teste próprio em `tests/test_player.c`; instalação de `missoes/M07/` sem alterar o `Makefile`.
- **Decisão técnica e justificativa:** usamos apenas `pilha.h` e uma função auxiliar `limpar_pilha` para esvaziar `avanco` ao ramificar sem precisar destruir/recriar a pilha. Em `anterior` e `avancar`, consultamos `pilha_topo` e empilhamos no destino antes de chamar `pilha_desempilhar` da origem, preservando o estado se faltar memória. O teste próprio ficou em `tests/test_player.c` para manter `missoes/M07/test_m07.c` igual ao do kit.
- **Problema encontrado e solução:** antes de criar `player.h`/`player.c`, `mingw32-make -n test_m07` acusou corretamente falta de `src/player.c`. Após criar os dois arquivos e validar a ordem das operações para falhas de alocação, compilou e passou sem avisos.
- **Evidências de testes:** `mingw32-make -n test_missoes` detectou `test_m07` automaticamente; GCC (`-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`) sem avisos; passaram `test_m07` (`M07: todos os testes passaram.`), `test_player` (`test_player: OK`) e toda a regressão (`test_musica`, `test_lse`, `test_pilha`, `test_m02` a `test_m06`).
- **Próxima ação:** M08 — implementar o TAD Fila (`src/fila.c`) por composição sobre a LSE.

## Missão M08 — 30/11
- **Integrantes e papéis:** Codificador: André Silveira | Revisor: Ygor Gutierrz
- **Objetivo:** implementar o TAD Fila (FIFO) em `src/fila.c` por composição com a LSE e otimizar `lse_inserir_fim` para O(1) adicionando `t_elem *fim` privado em `src/lse.c`, sem alterar APIs nem integrar a fila ao `player` ainda.
- **O que implementamos:** `fila_criar`, `fila_enfileirar`, `fila_desenfileirar`, `fila_frente` e `fila_destruir` em `src/fila.c`; comentários enxutos em `include/fila.h`; campo privado `t_elem *fim` em `src/lse.c` com atualização em todas as operações mutadoras (`criar`, `inserir_inicio`, `inserir_fim`, `inserir_ordenado`, `remover_inicio`, `remover`); instalação de `missoes/M08/` sem alterar o `Makefile`.
- **Decisão técnica e justificativa:** seguimos as duas etapas do enunciado — primeiro implementamos e testamos a fila com `lse_inserir_fim` ainda O(n), e só depois adicionamos `t_elem *fim` em `struct lse` eliminando o laço em `lse_inserir_fim` (O(1) confirmado por inspeção). Em `lse_remover`, `if (atual == lista->fim) lista->fim = anterior;` cobre tanto a remoção do último quanto a do único nó (`anterior == NULL`). Em `lse_inserir_ordenado`, `if (atual == NULL) lista->fim = novo;` cobre lista vazia, fim e empates no último nó.
- **Problema encontrado e solução:** antes de implementar `src/fila.c`, `test_m08.c` falhou na linha 21 (`Assertion failed: f&&g`) como esperado pelos stubs. Após a Etapa A passou tudo em O(n), e após a Etapa B continuou passando com `lista_mista` validando as atualizações do ponteiro `fim`.
- **Evidências de testes:** `mingw32-make -n test_missoes` detectou `test_m08` automaticamente; GCC (`-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`) sem avisos; aprovados `test_m08` (`M08: testes aprovados`, antes e depois da otimização), `test_fila` (`test_fila: OK` — agora todos os 4 testes do kit inicial passam) e toda a regressão (`test_musica`, `test_lse`, `test_pilha`, `test_player`, `test_m02` a `test_m07`).
- **Próxima ação:** M09 — integrar biblioteca, fila e controlador `player` no MiniPlayer.

## Missão M09 — 02/12
- **Integrantes e papéis:** Codificador: Ygor Gutierrz | Revisor: André Silveira
- **Objetivo:** integrar a fila FIFO (M08) ao controlador `player` (M07) adicionando `player_enfileirar`, `player_proxima` e `player_proximo`, sem implementar persistência nem exclusão de músicas.
- **O que implementamos:** novas declarações em `include/player.h`; campo privado `t_fila *fila` e as 3 funções em `src/player.c` (atualizando `player_criar` e `player_destruir`); demonstração integrada com biblioteca em `tests/test_miniplayer.c`; pasta `missoes/M09/` instalada.
- **Decisão técnica e justificativa:** em `player_proximo`, primeiro consultamos `fila_frente`, depois chamamos `player_reproduzir` e só no sucesso chamamos `fila_desenfileirar`, garantindo que uma falha de alocação no histórico não faça perder o item da fila. Reutilizamos `player_reproduzir`, então a regra de duplicata (consumir a fila sem alterar pilhas quando `prox == atual`) e a limpeza do avanço funcionam automaticamente.
- **Problema encontrado e solução:** como `src/player.c` passou a usar `fila.h`, o alvo `test_m07` (criado antes da fila existir) passou a precisar linkar `src/fila.c`. Para não alterar `missoes/M07/Makefile.incremental`, acrescentamos apenas `build/test_m07_incremental: src/fila.c` no `Makefile` principal (além de atualizar `test_player` e adicionar `test_miniplayer`).
- **Evidências de testes:** antes de declarar as funções novas, `test_m09.c` falhou na compilação como esperado; após implementar, `mingw32-make -n test_missoes` resolveu `test_m02` a `test_m09` sem erros e GCC (`-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`) compilou sem avisos com todos os testes passando (`test_m09`, `test_miniplayer`, `test_player` e regressão `M01`–`M08`).
- **Próxima ação:** M10 — persistência da biblioteca em arquivo textual (`include/persistencia.h` e `src/persistencia.c`).

## Missão M10 — 04/12
- **Integrantes e papéis:** Codificador: André Silveira | Revisor: Ygor Gutierrz
- **Objetivo:** criar o módulo `persistencia` (`include/persistencia.h` e `src/persistencia.c`) para salvar e carregar a biblioteca em formato textual `id;titulo;artista;duracao`, mantendo a LSE genérica e sem gravar ponteiros.
- **O que implementamos:** `biblioteca_salvar` (validação prévia antes de abrir com `"w"` e contexto `static` privado para `lse_percorrer`) e `biblioteca_carregar` (leitura com `fgetc` em buffer de 256 bytes, separação com `strchr` sem perder campos vazios, inteiros estritos com `strtol` e limpeza completa em erro) em `src/persistencia.c`; header `include/persistencia.h`; teste próprio + demonstração em duas execuções em `tests/test_persistencia.c`; pasta `missoes/M10/` instalada.
- **Decisão técnica e justificativa:** usamos `fgetc` em vez de `fgets` para detectar bytes `NUL` embutidos e linhas maiores que 256 bytes, e `strchr` em vez de `strtok` para não ignorar campos vazios como `1;;B;1`. Em `ler_inteiro`, rejeitamos espaços manualmente antes do `strtol` e checamos `errno == ERANGE` + `[INT_MIN, INT_MAX]` para funcionar igual em Windows e Linux.
- **Problema encontrado e solução:** antes de criar `src/persistencia.c`, `make -n test_m10` acusou falta do arquivo como esperado. Na demonstração de troca de biblioteca em `tests/test_persistencia.c`, garantimos criar a nova lista e o novo `player` antes de destruir o `player` antigo e só depois liberar a biblioteca antiga.
- **Evidências de testes:** `mingw32-make -n test_missoes` detectou `test_m10` automaticamente; GCC (`-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`) sem avisos; passaram `test_m10` (`M10: testes passaram`), `test_persistencia` (`test_persistencia: OK`), a demonstração em duas execuções (`salvar` → `carregar`) e toda a regressão (`M01`–`M09`).
- **Próxima ação:** M11 — integração e testes finais do MiniPlayer.

## Missão M11 — 07/12
- **Integrantes e papéis:** Codificador: Ygor Gutierrz | Revisor: André Silveira
- **Objetivo:** consolidar todos os módulos (M01–M10) na aplicação executável `build/miniplayer` com menu textual, sem criar novos TADs, executar regressão completa, testar persistência em duas execuções, escrever teste próprio de caso limite e preparar o roteiro da apresentação M12.
- **O que implementamos:** `miniplayer_executar` em `include/miniplayer.h` e `src/miniplayer.c` (menu com cadastro, listagem, localização com indicação de IDs duplicados, reprodução, consulta da atual, fila, navegação, salvar e carregar com troca segura), chamada em `src/main.c`, atualização de `$(APP)` e `test_miniplayer` no `Makefile`, teste próprio `teste_m11_casos_limite` em `tests/test_miniplayer.c` e pasta `missoes/M11/` instalada.
- **Decisão técnica e justificativa:** usamos `fgets` + `strtol` no menu para tratar entradas inválidas e `EOF` sem travar, validando campos de música já no cadastro para não gerar registros incompatíveis com a M10. Não adicionamos exclusão de músicas (opcional), evitando risco de referências pendentes no `player`. Na carga de arquivo (`12`), criamos a nova biblioteca e o novo `player` vazio antes de destruir os antigos, garantindo preservação da sessão em caso de erro.
- **Problema encontrado e solução:** (1) ao tentar compilar `make test_m11_san` no Windows (MSYS2 UCRT64 GCC 16.1.0), o linker retornou `cannot find -lasan` e `cannot find -lubsan`, pois o pacote MinGW-w64 não inclui as bibliotecas dos sanitizadores (e não há WSL nem Clang instalados na máquina). Registramos a limitação real no relatório e deixamos o alvo pronto para rodar em Linux antes da M12. (2) no teste automatizado em duas execuções via PowerShell, o pipe injetava BOM UTF-8 na primeira linha; passamos a usar redirecionamento limpo de arquivo (`< entrada.txt`), validando todas as opções sem erro.
- **Evidências de testes:** `mingw32-make -n all`, `test` e `test_missoes` resolvidos corretamente; GCC (`-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`) compilou sem avisos `miniplayer`, os 7 testes de `tests/` (`test_musica` a `test_persistencia`, incluindo `teste_m11_casos_limite`) e os 10 testes incrementais (`test_m02` a `test_m11`, imprimindo `M11: integracao aprovada`); duas execuções separadas de `build/miniplayer` confirmaram salvamento, recuperação e preservação da sessão com arquivo inválido.
- **Próxima ação:** M12 — ensaiar a demonstração em dupla e executar `make test_m11_san` em ambiente Linux no laboratório.
