# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| player | Histórico, avanço e fila de próximas | pilha, fila, musica |
| fila | Política FIFO | lse |
| persistencia | Salvar e carregar biblioteca em arquivo texto | lse, musica |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
```
MiniPlayer ──► Player ──► Pilha ──► LSE ──► t_elem (interno)
    │            ├───► Fila  ──► LSE
    │            └───► musica
    ├────────► Persistência ──► LSE, musica ──► arquivo texto
    └────────► LSE (biblioteca de músicas)
```

## Decisões técnicas
- **Por que `void *`?** Permite guardar qualquer tipo de dado (`int`, `t_musica`, etc.) na mesma LSE sem duplicar código e sem a lista precisar conhecer `t_musica`. Quando precisamos comparar, visitar ou liberar uma carga, passamos uma função callback (`t_comparador`, `t_lse_visitar`, `destruir_carga`).
- **Quem é dono das cargas?** Quem alocou o dado (no MiniPlayer, a biblioteca é dona das músicas). A LSE é dona só dos nós (`t_elem`); ela só libera as cargas se `lse_destruir` receber um callback diferente de `NULL`.
- **Como tratar referências compartilhadas?** A biblioteca é dona das músicas, enquanto `player` (histórico/avanço) e `fila` guardam só ponteiros para elas. Por isso, ao destruir histórico ou fila passamos `NULL` no callback para não liberar a mesma música duas vezes nem deixar ponteiros inválidos. Antes de apagar uma música da biblioteca, será preciso tirar as referências dela primeiro.
- **Quando adicionar ponteiro `fim`?** Adicionado na M08 dentro de `struct lse` (privado em `src/lse.c`), deixando `lse_inserir_fim` e `fila_enfileirar` em O(1) sem mudar `include/lse.h`.

## M01 — Módulo `musica` e memória dinâmica
- `t_musica` guarda os dados de uma música: `id`, `titulo[80]`, `artista[80]` e `duracao`.
- `musica_criar` aloca a struct no heap e faz uma cópia independente das strings, truncando com `'\0'` no final se passar do limite.
- `musica_destruir` recebe `void *carga` para já poder ser usada como callback de destruição da LSE.

## M02 — TADs, encapsulamento e contratos da LSE
- Separamos a interface pública (`include/lse.h`) da implementação (`src/lse.c`).
- `t_lse` é um tipo opaco (`typedef struct lse t_lse;`), então outros módulos não acessam `inicio`, `tamanho` nem `t_elem`.
- `t_elem` fica escondido em `src/lse.c` para que pilha e fila reutilizem as funções `lse_*` sem mexer em ponteiros de nó.

## M03 — Construção e percurso da lista
Encadeamento após inserir `c`, `b`, `a` (nessa ordem) no início:

```
t_lse: inicio ──► [a|•]──► [b|•]──► [c|NULL]     tamanho = 3
```

- `t_elem` e os campos de `t_lse` continuam privados em `src/lse.c`; `lse.h` só expõe `t_lse` e o callback `t_lse_visitar`.
- Dono do nó: a LSE (aloca em `lse_inserir_inicio` e libera em `lse_destruir`). Dono da carga: quem criou; a LSE só libera se receber um callback.
- O enunciado escreveu `t_visitar` na assinatura de `lse_percorrer`, mas definiu o `typedef` como `t_lse_visitar`; usamos `t_lse_visitar` para ficar coerente.

## M04 — Inserção no fim, busca e remoção
Estados e ponteiros alterados nas operações de remoção:

```
vazia:      inicio ──► NULL                                  tamanho = 0
um nó:      inicio ──► [a|NULL]                              remover(a): inicio = NULL
três nós:   inicio ──► [a|•]──► [b|•]──► [c|NULL]            tamanho = 3
  remover início (a): inicio = a->prox            -> inicio ──► [b]──► [c]
  remover meio   (b): a->prox = b->prox           -> [a]──► [c]
  remover fim    (c): b->prox = NULL              -> [a]──► [b]──► NULL
```

- Na M04, `lse_inserir_fim` percorre a lista até o último nó (`atual->prox == NULL`), com custo O(n), deixando o ponteiro `fim` para a M08.
- `lse_remover` usa dois ponteiros (`anterior` e `atual`): se `anterior == NULL`, atualiza `lista->inicio = atual->prox`; senão, liga `anterior->prox = atual->prox`.
- Callback `t_comparador`: a lista só chama `comparar(carga, chave)`; quem conhece `t_musica` é quem chama a função, mantendo `lse.c` independente.
- Dono do nó: a LSE (aloca em `inserir_*` e libera em `remover*`/`destruir`). Dono da carga: quem criou; `lse_remover` e `lse_remover_inicio` devolvem a carga sem liberá-la.
- O enunciado citou `t_comparador_lse`, mas o `lse.h` do kit já usava `t_comparador`; mantivemos `t_comparador`.

## M05 — Inserção ordenada e testes
Ponteiros `anterior`, `atual` e `novo` nas quatro situações de `lse_inserir_ordenado`:

```
1) Lista vazia (inserir 20):
   anterior = NULL, atual = NULL
   novo->prox = NULL; inicio = novo             -> inicio ──► [20|NULL]

2) Início (inserir 10 em [20]):
   anterior = NULL, atual = [20]
   novo->prox = [20]; inicio = novo             -> inicio ──► [10]──► [20|NULL]

3) Meio (inserir 25 em [10]──►[20]──►[30]):
   anterior = [20], atual = [30]
   novo->prox = [30]; [20]->prox = novo         -> [10]──►[20]──►[25]──►[30|NULL]

4) Fim (inserir 30 em [10]──►[20]):
   anterior = [20], atual = NULL
   novo->prox = NULL; [20]->prox = novo         -> [10]──►[20]──►[30|NULL]
```

Pseudocódigo da inserção ordenada estável:

```text
se lista == NULL ou comparar == NULL então retorne 0
novo <- alocar nó com carga
se novo == NULL então retorne 0
anterior <- NULL
atual <- lista->inicio
enquanto atual != NULL e comparar(atual->carga, carga_nova) <= 0 faça
    anterior <- atual
    atual <- atual->prox
novo->prox <- atual
se anterior == NULL então lista->inicio <- novo
senão anterior->prox <- novo
lista->tamanho <- lista->tamanho + 1
retorne 1
```

- **Estabilidade em empates:** o laço avança enquanto `atual != NULL && comparar(atual->carga, carga) <= 0`. Com `<= 0` (e não `< 0`), elementos com a mesma chave entram **depois** dos que já estavam na lista, mantendo a ordem de chegada.
- **Complexidade:** tempo **O(1)** no melhor caso (vazia ou início) e **O(n)** no caso médio e pior caso (meio ou fim); espaço extra **O(1)**.
- **Encapsulamento e memória:** `t_elem` segue privado em `src/lse.c` e a lista não conhece `t_musica`; a função só aloca o nó e guarda o ponteiro da carga.
- **Reflexões da M05:**
  - *Inserção no início O(1) vs. inserção ordenada O(n):* no início basta trocar `lista->inicio` em O(1); na inserção ordenada é preciso percorrer a lista até achar a posição certa (até `n` passos).
  - *Risco de critérios diferentes na mesma lista:* se a lista foi ordenada por um critério e inserirmos usando outro, o laço para no lugar errado e a lista perde a ordenação.
  - *Vários critérios sem alterar `lse.c`:* como a comparação vem do callback `comparar(carga_existente, carga_nova)`, basta passar funções diferentes (por título com `strcmp`, duração ou `id`) sem mexer em `lse.c`.
  - *Ordem de chaves iguais:* preservada (estável), pois `<= 0` passa por todos os empatados antes de inserir o novo nó.

## M06 — TAD Pilha por composição
Evolução do estado da pilha na sequência da Atividade 1 (empilhar A, B, C; consultar topo; desempilhar; empilhar D):

```
inicial:              topo ──► NULL
empilhar(A):          topo ──► [A|NULL]
empilhar(B):          topo ──► [B]──► [A|NULL]
empilhar(C):          topo ──► [C]──► [B]──► [A|NULL]
topo():               retorna C (pilha inalterada)
desempilhar():        retorna C -> topo ──► [B]──► [A|NULL]
empilhar(D):          topo ──► [D]──► [B]──► [A|NULL]
```

Ordem de saída restante ao desempilhar até esvaziar: **D, B, A** (política LIFO).

- **Composição:** `struct pilha { t_lse *lista; };` fica privada em `src/pilha.c`, e `include/pilha.h` expõe só o tipo opaco `t_pilha`. Todas as funções apenas chamam `lse.h` (`lse_criar`, `lse_inserir_inicio`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`), sem mexer em `t_elem`, nos campos da `t_lse` ou incluir `lse.c`.
- **Propriedade das cargas:** a pilha não copia as cargas e não valida carga `NULL` (na M06 usamos só cargas não nulas para não confundir com pilha vazia). No histórico (M07), as músicas pertencem à biblioteca, então a pilha será destruída com `destruir_carga = NULL`. O callback só deve ser passado quando a pilha for a única dona das cargas.
- **Complexidade:** `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar` e `pilha_topo` são **O(1)** (operações no início da LSE); `pilha_destruir` é **O(n)** (sem contar o callback).
- **Reflexões da M06:**
  - *Início O(1) vs. remover no fim da LSE:* no início basta ajustar `inicio`, em O(1). Remover no fim da LSE seria **O(n)** porque precisaríamos percorrer a lista inteira até achar o penúltimo nó para apontar o `prox` dele para `NULL`.
  - *Por que `pilha_topo` não remove:* consultar o topo é só leitura; se removesse, perderíamos o elemento do topo só por olhar.
  - *Por que destruir o histórico não libera as músicas:* a biblioteca é dona das músicas; liberar no histórico deixaria ponteiros inválidos na biblioteca e causaria liberação dupla depois.
  - *Composição vs. duplicação:* na composição, `pilha` reutiliza `lse` pela interface pública sem repetir código de nós e ponteiros; duplicar a lista repetiria lógica e daria mais margem para bugs e retrabalho.

## M07 — Histórico e navegação (`player`)
Novo módulo `player` (`include/player.h` e `src/player.c`) dependendo apenas de `pilha.h` e `musica.h` (sem acessar `lse.h` nem `t_elem`):

```
player -> (pilha historico, pilha avanco, t_musica *atual) -> pilha -> lse -> t_elem
```

Exemplo de estado (pilhas da base para o topo):
- `Criar`: `historico = []`, `atual = NULL`, `avanco = []`
- `Reproduzir A, B, C`: `historico = [A, B]`, `atual = C`, `avanco = []`
- `Anterior`, `Anterior`: `historico = []`, `atual = A`, `avanco = [C, B]`
- `Avançar`: `historico = [A]`, `atual = B`, `avanco = [C]`
- `Reproduzir D`: `historico = [A, B]`, `atual = D`, `avanco = []` (ramificação limpa o avanço)

- **Composição e encapsulamento:** `struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; };` fica privada em `src/player.c`. Toda navegação usa apenas `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir`.
- **Referências emprestadas:** o player não é dono das músicas; ele só guarda ponteiros. `player_destruir` chama `pilha_destruir(..., NULL)` nas duas pilhas e nunca libera as músicas. Também nunca empilhamos `NULL`.
- **Ordem segura em falha de alocação:** em `player_anterior` e `player_avancar`, primeiro consultamos `pilha_topo` na pilha de origem; depois tentamos `pilha_empilhar` a atual na pilha de destino; só se der certo chamamos `pilha_desempilhar` da origem. Em `player_reproduzir`, empilhamos a atual no histórico antes de limpar `avanco` e trocar `atual`. Assim, se faltar memória, o estado anterior fica intacto.
- **Complexidade:** `player_criar`, `player_anterior`, `player_avancar` e `player_atual` são **O(1)**; `player_reproduzir` é **O(1)** quando repete a mesma música ou `avanco` está vazio e **O(k)** quando precisa esvaziar `k` itens de `avanco`; `player_destruir` é **O(h + k)** (`h` itens no histórico e `k` no avanço).
- **Reflexões da M07:**
  - *Por que anterior e avançar custam O(1)?* Porque fazem só `pilha_topo`, `pilha_empilhar` e `pilha_desempilhar`, todas O(1) no topo da pilha.
  - *Por que selecionar outra música pode custar O(k)?* Porque ao tocar uma música diferente precisamos limpar todos os `k` elementos da pilha `avanco` um por um com `pilha_desempilhar`.
  - *Como impedir referências pendentes se a biblioteca excluir uma música?* Antes de liberar uma música na biblioteca, será preciso remover todas as referências a ela em `atual`, `historico` e `avanco` (ou limpar essas referências antes da exclusão, o que ficará para missões futuras).
  - *A mesma música pode aparecer em posições diferentes do histórico?* Sim. Ao tocar `A → B → A → C`, a música `A` aparece duas vezes no histórico porque ele guarda a ordem de reprodução (apenas ponteiros para a mesma música).

## M08 — TAD Fila e otimização da LSE
Simulação da fila da Atividade 1 (`A, B, C`, duas retiradas e uma inserção `D`):

```
inicial (A, B, C):    frente ──► [A]──► [B]──► [C|NULL] ◄── fim
desenfileirar():      retorna A -> frente ──► [B]──► [C|NULL] ◄── fim
desenfileirar():      retorna B -> frente ──► [C|NULL] ◄── fim
enfileirar(D):        frente ──► [C]──► [D|NULL] ◄── fim
```

- **Composição da fila:** `struct fila { t_lse *lista; };` fica privada em `src/fila.c`, delegando tudo para `include/lse.h` (`lse_criar`, `lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro`, `lse_destruir`), sem acessar `t_elem` nem campos da lista. A integração com `player` fica para a M09.
- **Otimização da LSE (`t_elem *fim`):** acrescentamos `t_elem *fim` apenas em `struct lse` dentro de `src/lse.c` (espaço extra O(1) por lista), preservando a interface pública de `include/lse.h`.
- **Invariantes da LSE com `fim`:**
  - Lista vazia: `inicio == NULL`, `fim == NULL` e `tamanho == 0`.
  - Lista não vazia: `inicio != NULL`, `fim != NULL`, `fim` alcançável a partir de `inicio`, `fim->prox == NULL` e número de nós igual a `tamanho`.
  - Um nó: `inicio == fim`.
- **Atualização de `fim` nas operações que alteram a lista:**
  - `lse_criar`: inicializa `inicio = NULL`, `fim = NULL`, `tamanho = 0`.
  - `lse_inserir_inicio`: se `fim == NULL` (lista era vazia), define `fim = novo`.
  - `lse_inserir_fim`: se `inicio == NULL`, liga `inicio = novo` e `fim = novo`; senão faz `fim->prox = novo; fim = novo;`.
  - `lse_inserir_ordenado`: se o novo nó entrar no fim (`atual == NULL`, inclusive em lista vazia ou empate no último elemento), atualiza `fim = novo`.
  - `lse_remover_inicio`: se a lista ficar vazia (`inicio == NULL`), zera `fim = NULL`.
  - `lse_remover`: se o nó removido era o último (`atual == fim`), atualiza `fim = anterior` (que já é `NULL` quando era o único nó).
  - `lse_destruir`: percorre a partir de `inicio` liberando cada nó e depois `free(lista)` (sem liberar `fim` separadamente).
- **Prova por inspeção de O(1) em `lse_inserir_fim`:** testes funcionais confirmam que o resultado está certo, mas não provam a complexidade. Olhando o código de `lse_inserir_fim` em `src/lse.c`, não existe nenhum `while` ou `for`: a função só aloca o nó e liga direto em `lista->fim->prox = novo; lista->fim = novo;`, sem percorrer nós.
- **Complexidade (Antes × Depois):**

| Operação | Antes (sem `fim`) | Depois (com `fim`) |
|---|---|---|
| Enfileirar (`lse_inserir_fim`) | O(n) | O(1) |
| Desenfileirar / frente | O(1) | O(1) |
| Inserir ordenado / remover por chave (pior caso) | O(n) | O(n) |
| Destruir | O(n) | O(n) |

## M09 — Integração da fila de reprodução
Integração da `t_fila` da M08 dentro de `struct player` (`src/player.c`), reunindo os três papéis: biblioteca (`t_lse`, dona das músicas), navegação (`t_pilha *historico`, `t_pilha *avanco`) e próximas (`t_fila *fila`).

Simulação da M09 (histórico e avanço: base → topo; fila: frente → fim):

| Ação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Reproduzir A | — | A | — | — |
| Enfileirar B, C | — | A | — | B, C |
| Próximo | A | B | — | C |
| Anterior | — | A | B | C |
| Próximo | A | C | — | — |
| Avançar (falha) | A | C | — | — |

- **Por que o avanço ficou vazio e por que Próximo ≠ Avançar:** `player_proximo` consome a frente da fila e chama `player_reproduzir`; como `C` é diferente da atual `A`, `player_reproduzir` limpa a pilha de avanço (assim a chamada seguinte de `player_avancar` retorna `0`). Já `player_anterior` e `player_avancar` navegam apenas nas pilhas e não mexem na fila.
- **Composição e encapsulamento:** `struct player` ganhou apenas `t_fila *fila` privada em `src/player.c`, usando somente as interfaces públicas de `pilha.h` e `fila.h` (sem acessar `lse.h` nem `t_elem`).
- **Falhas e consistência:** em `player_criar`, se `fila_criar()` falhar, liberamos `avanco`, `historico` e `p`. Em `player_proximo`, primeiro consultamos `fila_frente(p->fila)`; depois chamamos `player_reproduzir(p, prox)`; só se der certo (`1`) chamamos `fila_desenfileirar(p->fila)`. Se faltar memória ao empilhar no histórico dentro de `player_reproduzir`, a fila e o estado anterior continuam intactos.
- **Duplicatas e propriedade:** a mesma música pode entrar várias vezes na fila. Se a frente já for igual à música atual, `player_reproduzir` retorna `1` sem mudar as pilhas e `player_proximo` consome apenas uma entrada da fila. `player_destruir` chama `fila_destruir(p->fila, NULL)` e nunca libera músicas; na demonstração (`tests/test_miniplayer.c`), destruímos `player` antes de destruir a biblioteca.
- **Complexidade:** `player_enfileirar` e `player_proxima` são **O(1)** (graças à otimização da M08); `player_anterior` e `player_avancar` são **O(1)**; `player_proximo` é **O(k + 1)** (onde `k` é o tamanho do avanço limpo quando a música muda); `player_destruir` é **O(h + a + q)** (`h` histórico, `a` avanço, `q` fila).

## M10 — Persistência da biblioteca
Novo módulo `persistencia` (`include/persistencia.h` e `src/persistencia.c`), que usa apenas a interface pública da `lse` (`lse_percorrer`, `lse_criar`, `lse_inserir_fim`, `lse_destruir`) e de `musica` (`musica_criar`, `musica_destruir`), mantendo a LSE genérica e `t_elem` privado:

```
Salvar:   LSE -> lse_percorrer (validação + fprintf) -> arquivo texto
Carregar: arquivo texto -> fgetc + strchr + strtol -> musica_criar -> lse_inserir_fim -> nova LSE
```

- **Formato textual:** uma música por linha no formato `id;titulo;artista;duracao`, sem cabeçalho, preservando ordem e duplicatas. Textos têm de 1 a 79 bytes sem `;`, `\r`, `\n` ou `\0` (sem truncar); `id` é `int` (pode ser negativo) e `duracao >= 0`; arquivo vazio (0 bytes) gera biblioteca vazia. Aceita LF, CRLF e última linha sem quebra.
- **Callback sem contexto (`lse_percorrer`):** como o callback `void (*)(void *)` não recebe `FILE *`, usamos uma struct `static` privada (`ctx_salvar`) com `FILE *arquivo` e `int erro`, reinicializada a cada chamada. Limitação: solução sequencial, não reentrante e não *thread-safe*.
- **Limpeza em falha e proteção de arquivo:** em `biblioteca_salvar`, fazemos um primeiro `lse_percorrer` só de validação antes de abrir com `"w"`, evitando apagar um arquivo existente se houver registro inválido. Em `biblioteca_carregar`, se alguma linha falhar ou `lse_inserir_fim` falhar, liberamos a música não inserida (quando houver), fechamos o arquivo e chamamos `lse_destruir(lista, musica_destruir)`.
- **Troca segura de biblioteca e propriedade:** fila, histórico e música atual continuam temporários (só a biblioteca vai para disco). Ao trocar a biblioteca em execução, carregamos a nova lista e criamos um novo `player` antes de destruir o `player` antigo e só depois liberar a biblioteca antiga; se falhar, nada muda.
- **Limites do formato:** campos de texto não podem conter `;`, CR, LF ou NUL; erro de escrita durante `fprintf` pode deixar arquivo parcial (substituição atômica via arquivo temporário é extensão opcional).
- **Complexidade:** `biblioteca_salvar` **O(n)** (dois percursos), `biblioteca_carregar` **O(n)** (linhas limitadas a 256 bytes + `lse_inserir_fim` O(1) da M08) e destruição de lista parcial **O(n)**; memória auxiliar **O(1)** além da lista carregada O(n).
- **Reflexões da M10:**
  - *Por que não gravar os ponteiros?* Endereços de memória só existem enquanto o programa está rodando; em outra execução os dados ficam em outros endereços e os ponteiros antigos seriam inválidos.
  - *Como evitar vazamentos em arquivo inválido?* Em qualquer erro durante o carregamento, fechamos o `FILE *`, liberamos eventual `t_musica` ainda não inserida e destruímos toda a lista parcial com `lse_destruir(lista, musica_destruir)`.
  - *Como proteger o arquivo de falhas de escrita?* Validamos todos os registros antes de abrir o arquivo com `"w"` (não truncando arquivo existente se houver dado inválido) e conferimos o retorno de `fprintf`, `ferror` e `fclose` (e numa melhoria futura daria para gravar num arquivo temporário e renomear só no sucesso).

## M11 — Integração final e aplicação executável
Consolidação de todos os módulos das M01–M10 na aplicação executável `build/miniplayer` (`include/miniplayer.h`, `src/miniplayer.c` e `src/main.c`), sem criar novos TADs e preservando todas as interfaces e contratos anteriores.

- **Integração pelo menu textual (`miniplayer_executar`):** usa apenas os headers públicos (`musica.h`, `lse.h`, `player.h` e `persistencia.h`), oferecendo cadastro, listagem, localização por ID, reprodução simulada, consulta da atual, enfileirar, consulta da próxima, próximo (consumo da fila), anterior, avançar, salvar e carregar.
- **Leitura segura de entradas:** todas as leituras de `stdin` usam `fgets` com descarte de excesso de linha e conversão estrita com `strtol`, tratando entradas inválidas, estruturas vazias, falhas e `EOF` sem travar ou encerrar abruptamente. No cadastro, já validamos título/artista (1 a 79 bytes sem `;`) e duração (`>= 0`) para manter compatibilidade com o formato M10.
- **Como distinguimos IDs duplicados:** a biblioteca aceita músicas com o mesmo ID (compatível com a M10, que preserva duplicatas). Na listagem (`2`) e na localização (`3`), cada música é exibida com sua posição na lista (`[1]`, `[2]`, ...) junto de título, artista e duração. Nas ações que selecionam por ID (`4` reproduzir e `6` enfileirar), `lse_buscar` retorna a **primeira ocorrência** na ordem da lista (aviso mostrado no cadastro duplicado e na busca).
- **Troca segura ao carregar biblioteca:** na opção `12`, carregamos primeiro `nova_bib = biblioteca_carregar(...)` e criamos `novo_player = player_criar()`; só depois que ambos dão certo destruímos o `player` antigo e em seguida a `biblioteca` antiga. Se o arquivo não existir ou for inválido, a sessão ativa continua intacta.
- **Propriedade e encerramento:** a biblioteca é dona das músicas e o `player` apenas empresta referências. Não implementamos exclusão de músicas na aplicação (opcional segundo o enunciado), evitando referências pendentes no `player`. Ao sair (`0` ou `EOF`), destruímos `player` antes de destruir `biblioteca`.
- **Alvo do `Makefile`:** `$(APP)` passou a ligar todos os módulos (`src/main.c`, `src/miniplayer.c`, `src/player.c`, `src/pilha.c`, `src/fila.c`, `src/lse.c`, `src/musica.c` e `src/persistencia.c`).
